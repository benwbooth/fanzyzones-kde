{
  description = "FanzyZones KDE - FancyZones-style KWin layouts controlled from a Plasma applet";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
    rust-overlay = {
      url = "github:oxalica/rust-overlay";
      inputs.nixpkgs.follows = "nixpkgs";
    };
  };

  outputs = inputs@{ self, nixpkgs, flake-utils, rust-overlay }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        overlays = [ (import rust-overlay) ];
        pkgs = import nixpkgs {
          inherit system overlays;
        };

        # The backend is pure Rust now (no Qt). This builds a normal (glibc)
        # package for Nix users; the portable static-musl artifact for other
        # distros is produced by the CI workflow (cargo --target musl), which is
        # far less friction than coaxing buildRustPackage onto pkgsStatic.
        # musl cross toolchain so `cargo build --target x86_64-unknown-linux-musl`
        # produces the portable static binary locally (same as the CI release).
        muslPkgs = pkgs.pkgsCross.musl64;
        muslCc = "${muslPkgs.stdenv.cc}/bin/${muslPkgs.stdenv.cc.targetPrefix}cc";

        rustToolchain = pkgs.rust-bin.stable.latest.default.override {
          extensions = [ "rust-src" "rust-analyzer" ];
          targets = [ "x86_64-unknown-linux-musl" ];
        };

        # CLI tools the wrapper puts on PATH at runtime (the binary shells out to
        # these — it does NOT link them): kpackagetool6, kwriteconfig6/kreadconfig6,
        # busctl, qdbus6, xdg-open.
        runtimeDeps = with pkgs; [
          kdePackages.kpackage
          kdePackages.kconfig
          kdePackages.qttools
          kdePackages.dolphin
          systemd
          xdg-utils
          curl
        ];

        nativeInput = pkgs.callPackage ./native {};

        # The package's own copies; --set-default so devloop's checkout
        # paths (its conf's ENV, for QML edits without a rebuild) still win.
        installResources = ''
          mkdir -p $out/share/fanzyzones-kde
          cp -R kwin-script $out/share/fanzyzones-kde/kwin-script
          cp -R kwin-effect $out/share/fanzyzones-kde/kwin-effect
          cp -R ${nativeInput}/share/fanzyzones-kde/native \
            $out/share/fanzyzones-kde/kwin-effect/contents/ui/native
          chmod -R u+w $out/share/fanzyzones-kde/kwin-effect/contents/ui/native
          mkdir -p $out/share/plasma/plasmoids
          cp -R plasma-applet $out/share/plasma/plasmoids/com.benwbooth.fanzyzones
          mkdir -p $out/share/icons
          cp -R resources/icons/hicolor $out/share/icons/
          wrapProgram $out/bin/fanzyzones-kde \
            --prefix PATH : ${pkgs.lib.makeBinPath runtimeDeps} \
            --set-default FANZYZONES_KDE_RUNTIME_PATH ${pkgs.lib.makeBinPath runtimeDeps} \
            --set-default FANZYZONES_KDE_KWIN_SCRIPT_DIR "$out/share/fanzyzones-kde/kwin-script" \
            --set-default FANZYZONES_KDE_EFFECT_DIR "$out/share/fanzyzones-kde/kwin-effect" \
            --set-default FANZYZONES_KDE_NATIVE_DIR "$out/share/fanzyzones-kde/kwin-effect/contents/ui/native" \
            --set-default FANZYZONES_KDE_PLASMOID_DIR "$out/share/plasma/plasmoids/com.benwbooth.fanzyzones" \
            --set-default FANZYZONES_KDE_ICON_THEME_DIR "$out/share/icons" \
            --set-default FANZYZONES_KDE_TRAY_ICON_SOURCE "$out/share/icons/hicolor/scalable/status/fanzyzones-kde.svg"
        '';

        cargoDeps = pkgs.rustPlatform.importCargoLock { lockFile = ./Cargo.lock; };
        src = pkgs.lib.cleanSourceWith {
          src = ./.;
          filter = path: type: !(type == "directory" && baseNameOf path == "target") && baseNameOf path != "result" && baseNameOf path != ".direnv";
        };
        # Build in a persistent target directory (/var/tmp/cargo-nix, exposed
        # to the sandbox by the system flake) so rebuilds only recompile what
        # changed. Falls back to a throwaway directory when it isn't there.
        # kache stays out of these builds: CARGO_HOME is the build's own.
        persistentCargo = name: cargoArgs: ''
          runHook preBuild
          workDir=$TMPDIR/cargo-nix
          if [ -w /var/tmp/cargo-nix ]; then
            workDir=/var/tmp/cargo-nix/${name}
          fi
          # The store vendor copy only changes with Cargo.lock; the per-build
          # copy gets new mtimes, which would rebuild every dependency.
          # A fixed path for the vendored crates (a symlink, set under the lock
          # below): cargo fingerprints each dependency by its path, so a new
          # vendor folder in the store (any Cargo.lock change) rebuilt them all.
          sed -i "s|^directory = .*|directory = \"$workDir/vendor\"|" "$NIX_BUILD_TOP/.cargo/config.toml"
          (
            # Writable by everyone: each build may run as a different nixbld
            # user. Kept to this subshell so the outputs get normal modes.
            umask 000
            mkdir -p "$workDir/src" "$workDir/target"
            touch "$workDir"
            # One build at a time in this directory: devloop's builds of the
            # working tree (home-services devloop/nix-dev-build) run these
            # same steps, and two syncs into src/ would mix their files.
            exec {lock}>>"$workDir/.lock"
            flock "$lock"
            ln -sfn ${cargoDeps} "$workDir/vendor.new" && mv -fT "$workDir/vendor.new" "$workDir/vendor"
            # Nix seeds GCC with the output's hash (-frandom-seed), which
            # differs per commit and in devloop's builds; bindgen reruns on
            # any change to its clang flags, and everything above it with
            # it. A fixed seed keeps builds deterministic and reusable.
            for v in $(env | sed -n 's/^\([A-Za-z_][A-Za-z0-9_]*\)=.*-frandom-seed=.*/\1/p'); do
              case ''${!v} in *-frandom-seed=*)
                export "$v=$(sed 's/-frandom-seed=[^ ]*/-frandom-seed=${name}/g' <<<"''${!v}")" ;;
              esac
            done
            # Only rewrite files whose content changed (cargo checks mtimes).
            rsync -rc --no-times --no-perms --chmod=a+rwX --delete ./ "$workDir/src/"
            # mold links several times faster than the default linker.
            export RUSTFLAGS="''${RUSTFLAGS:-} -C link-arg=-fuse-ld=mold"
            # The linker wrapper rejects output paths outside the build dir.
            export NIX_ENFORCE_PURITY=0
            cd "$workDir/src"
            # cxx-qt copies its QML exports with fs::copy, which also
            # chmods the destination: that fails on a file left by another
            # nixbld user. The exports are regenerated every build anyway.
            rm -rf "$workDir/target/cxxqt"
            # Build scripts that copy files out of the read-only store
            # (fs::copy keeps the mode): libsqlite3-sys its bindings,
            # libssh2-sys and lzfse-sys their headers. A copy left by
            # another nixbld user is read-only to this one and the script
            # panics (lzfse.h, 2026-11-25). Any build-script run whose out/
            # holds a file this user can't write goes, fingerprint
            # included: with only out/ removed cargo still thinks the
            # script ran and the crate then fails to find its outputs.
            for d in "$workDir"/target/*/build/*; do
              [ -d "$d/out" ] || continue
              if [ -n "$(find "$d/out" -type f ! -writable -print -quit 2>/dev/null)" ]; then
                rm -rf "$d" "$(dirname "$(dirname "$d")")/.fingerprint/$(basename "$d")"
                continue
              fi
            done
            # fs::copy also chmods its destination, which only the owner
            # may: a writable file another nixbld user left in a build
            # script's out/ still fails (tree-sitter's stdlib-symbols.txt,
            # 2026-11-30). Copy such files over themselves (mode and times
            # kept) so this user owns them; cheaper than rerunning scripts.
            find "$workDir"/target -path '*/build/*/out/*' -type f ! -user "$(id -u)" -print0 2>/dev/null |
              while IFS= read -r -d "" f; do
                cp -p "$f" "$f.own" 2>/dev/null && mv -f "$f.own" "$f" || rm -f "$f.own"
              done
            # A build script that copies a read-only file out of the store
            # (libsqlite3-sys's bindgen.rs) leaves a read-only copy, and its next
            # run can't copy over it: make such files writable first.
            find "$workDir"/target -path '*/build/*/out/*' -type f -user "$(id -u)" ! -perm -u+w \
              -exec chmod a+rwX {} + 2>/dev/null || true
            # The dev profile for incremental builds, but optimized as for
            # everyday use (it's the installed app): -O3, no debug info, no
            # debug assertions or overflow checks, whatever Cargo.toml's
            # dev profile says (it's for quick test builds).
            CARGO_PROFILE_DEV_OPT_LEVEL=3 CARGO_PROFILE_DEV_DEBUG=false \
            CARGO_PROFILE_DEV_DEBUG_ASSERTIONS=false CARGO_PROFILE_DEV_OVERFLOW_CHECKS=false \
            CARGO_HOME="$NIX_BUILD_TOP/.cargo" CARGO_TARGET_DIR="$workDir/target" \
              cargo build ${cargoArgs} --offline --locked -j "$NIX_BUILD_CORES"
            find "$workDir/target" -mindepth 1 -user "$(id -u)" ! -perm -o+w -exec chmod a+rwX {} + 2>/dev/null || true
          )
          ln -sfn "$workDir/target" target
          runHook postBuild
        '';

      in
      {
        packages.native-input = nativeInput;
        # Explicit opt-in test tool. It is not a dependency of the shipped package.
        packages.integration-input = pkgs.callPackage ./tests/integration/native-driver {};
        packages.default = pkgs.rustPlatform.buildRustPackage {
          pname = "fanzyzones-kde";
          # Single source of truth: read the version straight from Cargo.toml so
          # the store path can never drift from the actual binary version.
          version = (builtins.fromTOML (builtins.readFile ./Cargo.toml)).package.version;
          inherit src cargoDeps;

          nativeBuildInputs = [ pkgs.makeWrapper pkgs.rsync pkgs.mold pkgs.flock ];

          # The dev profile (optimized, incremental). devloop runs these same
          # steps on the working tree at every save, in the same directory, so
          # the system's build of a commit compiles nothing.
          buildPhase = persistentCargo "fanzyzones-kde" "--profile dev --bin fanzyzones-kde";
          installPhase = ''
            runHook preInstall
            install -Dm755 target/debug/fanzyzones-kde $out/bin/fanzyzones-kde
            ${installResources}
            runHook postInstall
          '';
          # (node --test tests/workspace.test.mjs: run it from the dev shell.)
          doCheck = false;

          meta = with pkgs.lib; {
            description = "KDE Plasma applet and KWin script for FancyZones-style window layouts";
            license = licenses.mit;
            platforms = platforms.linux;
            mainProgram = "fanzyzones-kde";
          };
        };

        devShells.default = pkgs.mkShell {
          FLAKE_INPUTS = builtins.concatStringsSep ":" (
            map (input: input.outPath) (
              builtins.attrValues (builtins.removeAttrs inputs [ "self" ])
            )
          );

          packages = [ rustToolchain pkgs.pkg-config pkgs.nodejs pkgs.kdePackages.qtdeclarative pkgs.wayland pkgs.wayland-scanner ] ++ runtimeDeps ++ (with pkgs; [
            cargo-watch
            clippy
            rust-analyzer
            rustfmt
          ]);

          RUST_SRC_PATH = "${rustToolchain}/lib/rustlib/src/rust/library";
          FAKE_INPUT_XML = "${pkgs.kdePackages.plasma-wayland-protocols}/share/plasma-wayland-protocols/fake-input.xml";

          # Static musl release build: cargo build --release --target x86_64-unknown-linux-musl
          CARGO_TARGET_X86_64_UNKNOWN_LINUX_MUSL_LINKER = muslCc;
          CARGO_TARGET_X86_64_UNKNOWN_LINUX_MUSL_RUSTFLAGS = "-C target-feature=+crt-static";

          shellHook = ''
            echo "FanzyZones KDE development environment"
            echo "Run 'cargo test' or 'cargo run -- install --reload'"
            export FANZYZONES_KDE_KWIN_SCRIPT_DIR="$PWD/kwin-script"
            export FANZYZONES_KDE_EFFECT_DIR="$PWD/kwin-effect"
            export FANZYZONES_KDE_PLASMOID_DIR="$PWD/plasma-applet"
            export FANZYZONES_KDE_ICON_THEME_DIR="$PWD/resources/icons"
            export FANZYZONES_KDE_TRAY_ICON_SOURCE="$PWD/resources/icons/hicolor/scalable/status/fanzyzones-kde.svg"
          '';
        };
      })
      // {
        # Home Manager module — declarative install. FanzyZones' Plasma/KWin
        # integration is stateful (kwinrc settings, the KWin script, the tray
        # item, kpackagetool registration), so it can't live purely in the Nix
        # store; the module installs the package and runs its installer on
        # activation so there's no manual `install` step.
        homeManagerModules.default = { config, lib, pkgs, ... }:
          let
            cfg = config.programs.fanzyzones-kde;
          in
          {
            options.programs.fanzyzones-kde = {
              enable =
                lib.mkEnableOption "FanzyZones KDE (FancyZones-style tiling for Plasma 6)";
              package = lib.mkOption {
                type = lib.types.package;
                default = self.packages.${pkgs.stdenv.hostPlatform.system}.default;
                defaultText = lib.literalExpression "fanzyzones-kde.packages.\${system}.default";
                description = "The fanzyzones-kde package to install.";
              };
            };

            config = lib.mkIf cfg.enable {
              home.packages = [ cfg.package ];

              # Best-effort: register the applet/KWin script + write settings and
              # reload. `|| true` so a switch from a TTY (no live session to
              # reload) never fails; the install/config steps still apply and
              # take effect on the next Plasma session.
              home.activation.fanzyzonesKde =
                lib.hm.dag.entryAfter [ "writeBoundary" ] ''
                  run ${lib.getExe cfg.package} install --reload || true
                '';
            };
          };
      };
}
