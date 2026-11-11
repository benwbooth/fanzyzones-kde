// FanzyZones KDE KWin script.
import QtQuick
import org.kde.kwin
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.components as PlasmaComponents

Item {
    id: root

    // keyboard_shortcuts_enabled must be present at creation time: the
    // ShortcutHandler.sequence bindings below are evaluated when the components
    // are built (before loadSettings() runs), so an empty object would register
    // every global shortcut with an empty key and leave them permanently unbound.
    property var settings: ({ "keyboard_shortcuts_enabled": true })
    property int currentLayout: 0
    property var scopedLayouts: ({})
    property var connectedWindows: ({})
    property var savedWindows: ({})
    property var managedDesktops: []
    property bool moving: false
    property bool moved: false
    property bool overlayForced: false
    property bool layoutPreviewActive: false
    property var movingWindow: null
    property int highlightedZone: -1
    property var activeArea: Qt.rect(0, 0, 1, 1)
    property var activeScreen: null
    property var lastDesktopBeforeSwitch: null
    // Monotonic recency counter. Each time a real (non-skipped) window is
    // activated we stamp it with the next value, so we can recover "the window
    // the user was last using" even after focus moves to a skipped window like
    // the applet popup — far more reliable than the topmost stacking-order
    // window, which background helpers (e.g. Steam's hidden always-on-top
    // windows) can otherwise win.
    property int fzMruCounter: 0
    // The real window that held focus immediately before the current active
    // window. When the applet popup (a skipped window) steals focus to show
    // the zone menu, this still points at the window the user was looking at,
    // so a menu click snaps that window — not whichever window happened to
    // grab focus most in the past (the lifetime MRU counter can be dominated
    // by a background focus-stealer, e.g. Anki re-activating itself).
    property var fzLastRealActive: null

    function log(message) {
        if (settings.debug)
            print("FanzyZones KDE: " + message);
    }

    DBusCall {
        id: workspaceCommand
        service: "com.benwbooth.FanzyZones"
        path: "/com/benwbooth/FanzyZones"
        dbusInterface: "com.benwbooth.FanzyZones"
        method: "InvokeAction"
        onFailed: root.log("workspace navigation command failed")
    }
    function workspaceAction(action) {
        workspaceCommand.arguments = [JSON.stringify({ action: "workspace", command: { action: action } })];
        workspaceCommand.call();
    }

    function defaultLayouts() {
        return [
            {
                "id": "builtin.two-panes",
                "name": "Two Panes",
                "is_built_in": true,
                "padding": 0,
                "zones": [
                    {"id": 0, "name": "Left", "x": 0, "y": 0, "width": 0.5, "height": 1},
                    {"id": 1, "name": "Right", "x": 0.5, "y": 0, "width": 0.5, "height": 1}
                ]
            },
            {
                "id": "builtin.two-panes-wide",
                "name": "Two Panes (Wide + Side)",
                "is_built_in": true,
                "padding": 0,
                "zones": [
                    {"id": 0, "name": "Main", "x": 0, "y": 0, "width": 0.7, "height": 1},
                    {"id": 1, "name": "Side", "x": 0.7, "y": 0, "width": 0.3, "height": 1}
                ]
            },
            {
                "id": "builtin.three-panes",
                "name": "Three Panes",
                "is_built_in": true,
                "padding": 0,
                "zones": [
                    {"id": 0, "name": "Left", "x": 0, "y": 0, "width": 0.3333333333, "height": 1},
                    {"id": 1, "name": "Center", "x": 0.3333333333, "y": 0, "width": 0.3333333333, "height": 1},
                    {"id": 2, "name": "Right", "x": 0.6666666667, "y": 0, "width": 0.3333333333, "height": 1}
                ]
            },
            {
                "id": "builtin.three-panes-ultrawide",
                "name": "Three Panes (Ultrawide)",
                "is_built_in": true,
                "padding": 0,
                "zones": [
                    {"id": 0, "name": "Left", "x": 0, "y": 0, "width": 0.25, "height": 1},
                    {"id": 1, "name": "Center", "x": 0.25, "y": 0, "width": 0.5, "height": 1},
                    {"id": 2, "name": "Right", "x": 0.75, "y": 0, "width": 0.25, "height": 1}
                ]
            },
            {
                "id": "builtin.quarters",
                "name": "Quarters",
                "is_built_in": true,
                "padding": 0,
                "zones": [
                    {"id": 0, "name": "Top-Left", "x": 0, "y": 0, "width": 0.5, "height": 0.5},
                    {"id": 1, "name": "Top-Right", "x": 0.5, "y": 0, "width": 0.5, "height": 0.5},
                    {"id": 2, "name": "Bottom-Left", "x": 0, "y": 0.5, "width": 0.5, "height": 0.5},
                    {"id": 3, "name": "Bottom-Right", "x": 0.5, "y": 0.5, "width": 0.5, "height": 0.5}
                ]
            },
            {
                "id": "builtin.priority-left",
                "name": "Priority (Left Focus)",
                "is_built_in": true,
                "padding": 0,
                "zones": [
                    {"id": 0, "name": "Focus", "x": 0, "y": 0, "width": 0.6, "height": 1},
                    {"id": 1, "name": "Top-Right", "x": 0.6, "y": 0, "width": 0.4, "height": 0.5},
                    {"id": 2, "name": "Bottom-Right", "x": 0.6, "y": 0.5, "width": 0.4, "height": 0.5}
                ]
            },
            {
                "id": "builtin.grid-3x3",
                "name": "Grid 3x3",
                "is_built_in": true,
                "padding": 0,
                "zones": [
                    {"id": 0, "name": "Zone 1", "x": 0, "y": 0, "width": 0.3333333333, "height": 0.3333333333},
                    {"id": 1, "name": "Zone 2", "x": 0.3333333333, "y": 0, "width": 0.3333333333, "height": 0.3333333333},
                    {"id": 2, "name": "Zone 3", "x": 0.6666666667, "y": 0, "width": 0.3333333333, "height": 0.3333333333},
                    {"id": 3, "name": "Zone 4", "x": 0, "y": 0.3333333333, "width": 0.3333333333, "height": 0.3333333333},
                    {"id": 4, "name": "Zone 5", "x": 0.3333333333, "y": 0.3333333333, "width": 0.3333333333, "height": 0.3333333333},
                    {"id": 5, "name": "Zone 6", "x": 0.6666666667, "y": 0.3333333333, "width": 0.3333333333, "height": 0.3333333333},
                    {"id": 6, "name": "Zone 7", "x": 0, "y": 0.6666666667, "width": 0.3333333333, "height": 0.3333333333},
                    {"id": 7, "name": "Zone 8", "x": 0.3333333333, "y": 0.6666666667, "width": 0.3333333333, "height": 0.3333333333},
                    {"id": 8, "name": "Zone 9", "x": 0.6666666667, "y": 0.6666666667, "width": 0.3333333333, "height": 0.3333333333}
                ]
            }
        ];
    }

    function loadSettings() {
        const defaults = {
            "version": 1,
            "snap_mode": "modifier",
            "modifiers": ["shift"],
            "snap_trigger_distance": 40,
            "active_layout": 0,
            "display_layouts": {},
            "gap": 0,
            "outer_padding": 0,
            "enable_zone_overlay": true,
            "enable_zone_selector": false,
            "enable_edge_snapping": false,
            "remember_window_geometries": true,
            "keyboard_shortcuts_enabled": true,
            "highlight_color": {"red": 0.18, "green": 0.48, "blue": 0.96},
            "overlay_opacity": 0.35,
            "show_zone_numbers": true,
            "track_layout_per_screen": false,
            "track_layout_per_desktop": false,
            "auto_snap_new_windows": false,
            "dynamic_workspaces": true,
            "keep_empty_middle_desktops": false,
            "macsimize_fullscreen": true,
            "macsimize_maximized": true,
            "macsimize_move_to_last_desktop": false,
            "macsimize_exclusive_desktops": true,
            "skipped_window_classes": [
                "krunner",
                "ksmserver",
                "ksmserver-logout-greeter",
                "ksplashqml",
                "kwin",
                "kwin_wayland",
                "org.kde.plasmashell",
                "org.kde.spectacle",
                "org.kde.yakuake",
                "plasmashell"
            ],
            "debug": false,
            "layouts": defaultLayouts()
        };

        let parsed = {};
        try {
            parsed = JSON.parse(KWin.readConfig("settingsJson", "{}"));
        } catch (error) {
            print("FanzyZones KDE: could not parse settingsJson: " + error);
        }

        settings = Object.assign({}, defaults, parsed);
        if (!settings.layouts || settings.layouts.length === 0)
            settings.layouts = defaultLayouts();
        if (settings.active_layout < 0 || settings.active_layout >= settings.layouts.length)
            settings.active_layout = 0;
        currentLayout = settings.active_layout;
    }

    function windows() {
        if (Workspace.windowList)
            return Workspace.windowList();
        return Workspace.stackingOrder || [];
    }

    function windowId(client) {
        if (!client)
            return "";
        if (client.internalId)
            return client.internalId.toString();
        if (client.windowId)
            return client.windowId.toString();
        return String(client.caption) + ":" + String(client.resourceClass);
    }

    function windowClass(client) {
        if (!client || !client.resourceClass)
            return "";
        return client.resourceClass.toString().toLowerCase();
    }

    function windowCaption(client) {
        if (!client || !client.caption)
            return "";
        return client.caption.toString().toLowerCase();
    }

    function isFanzyZonesWindow(client) {
        const caption = root.windowCaption(client);
        return caption === "fanzyzones" || caption.indexOf("fanzyzones ") === 0;
    }

    function isSkippedWindow(client) {
        if (settings.nested_enabled)
            return true;
        if (!client)
            return true;
        if (root.isFanzyZonesWindow(client))
            return true;
        if (!client.normalWindow || client.skipTaskbar || client.popupWindow || client.desktopWindow || client.dock)
            return true;
        const klass = windowClass(client);
        return !klass || settings.skipped_window_classes.indexOf(klass) !== -1;
    }

    function windowsInStackingOrder() {
        if (Workspace.stackingOrder)
            return Workspace.stackingOrder;
        if (Workspace.windowList)
            return Workspace.windowList();
        return [];
    }

    // A window that died while focused (its client process gone) can stay
    // stuck reporting active=true even though it is no longer the workspace's
    // active window. KWin keeps exactly one real active window, so that
    // contradiction marks a ghost: never let it be a snap target. This is the
    // only in-script signal — KWin exposes no surface/paint state to scripts,
    // and a ghost is otherwise identical to a live window (same class, pid,
    // skip flags), so a dead-process window can't be told apart any other way.
    function isGhostWindow(client) {
        return !!client && client.active === true && client !== Workspace.activeWindow;
    }

    function isCandidateWindow(client) {
        if (root.isSkippedWindow(client))
            return false;
        if (client.minimized || client.hidden || client.hiddenByShowDesktop)
            return false;
        if (root.isGhostWindow(client))
            return false;
        if (client.onAllDesktops)
            return true;
        if (!client.desktops || client.desktops.length === 0)
            return true;
        return client.desktops.indexOf(Workspace.currentDesktop) !== -1;
    }

    // Stamp a window as most-recently-used when it gains focus, so menu-driven
    // actions can target it even after the popup steals activation. Skipped
    // windows (the applet popup, OSDs) are ignored, so fzLastRealActive keeps
    // pointing at the real window focused just before the popup opened.
    function markActive(client) {
        if (client && !root.isSkippedWindow(client)) {
            client.fzMru = ++root.fzMruCounter;
            root.fzLastRealActive = client;
        }
    }

    function mruValue(client) {
        return (client && typeof client.fzMru === "number") ? client.fzMru : -1;
    }

    function targetWindow() {
        const active = Workspace.activeWindow;
        if (root.isCandidateWindow(active))
            return active;

        // Active window is skipped (e.g. the applet popup holds focus). The
        // window the user was using is the real window focused right before it.
        if (root.isCandidateWindow(root.fzLastRealActive))
            return root.fzLastRealActive;

        // No usable last-active window (it was closed or moved off-desktop).
        // Prefer the most-recently-activated real window rather than the
        // topmost in the stacking order, which can be a background helper.
        const all = root.windowsInStackingOrder();
        let best = null;
        let bestMru = -1;
        for (let i = 0; i < all.length; i++) {
            const client = all[i];
            if (client === active || !root.isCandidateWindow(client))
                continue;
            const mru = root.mruValue(client);
            if (mru > bestMru) {
                bestMru = mru;
                best = client;
            }
        }
        if (best)
            return best;

        // No recency info yet: fall back to the topmost candidate.
        for (let i = all.length - 1; i >= 0; i--) {
            const client = all[i];
            if (client === active)
                continue;
            if (root.isCandidateWindow(client))
                return client;
        }
        return null;
    }

    function refreshArea(client) {
        activeScreen = client && client.screen ? client.screen : Workspace.activeScreen;
        try {
            activeArea = Workspace.clientArea(KWin.MaximizeArea, activeScreen, Workspace.currentDesktop);
        } catch (error) {
            activeArea = Workspace.clientArea(KWin.FullScreenArea, activeScreen, Workspace.currentDesktop);
        }
    }

    function layoutKey() {
        const parts = [];
        if (settings.track_layout_per_screen && Workspace.activeScreen)
            parts.push(Workspace.activeScreen.name);
        if (settings.track_layout_per_desktop && Workspace.currentDesktop)
            parts.push(Workspace.currentDesktop.id || Workspace.currentDesktop.name);
        return parts.join(":");
    }

    function activeLayoutIndex() {
        const key = layoutKey();
        if (key.length > 0) {
            if (scopedLayouts[key] === undefined)
                scopedLayouts[key] = currentLayout;
            return scopedLayouts[key];
        }
        return currentLayout;
    }

    function setActiveLayout(index) {
        if (index < 0 || index >= settings.layouts.length)
            return;
        const key = layoutKey();
        if (key.length > 0)
            scopedLayouts[key] = index;
        currentLayout = index;
        highlightedZone = -1;
    }

    function activeLayout() {
        return settings.layouts[root.activeLayoutIndex()];
    }

    function cycleLayout(delta) {
        if (settings.nested_enabled) return;
        const count = settings.layouts ? settings.layouts.length : 0;
        if (count === 0)
            return;
        let next = (root.activeLayoutIndex() + delta) % count;
        if (next < 0)
            next += count;
        root.switchLayout(next);
    }

    // Keyboard layout switch: update runtime layout, show feedback, and persist
    // through the daemon so the tray menu/config reflect it.
    function switchLayout(index) {
        if (settings.nested_enabled) return;
        root.setActiveLayout(index);
        root.syncKwinTiles();
        root.flashLayoutPreview();
        root.persistActiveLayout(index);
    }

    function persistActiveLayout(index) {
        try {
            callDBus(
                "com.benwbooth.FanzyZones",
                "/com/benwbooth/FanzyZones",
                "com.benwbooth.FanzyZones",
                "InvokeAction",
                JSON.stringify({"action": "syncActiveLayout", "layout": index, "closeMenu": false})
            );
        } catch (error) {
            root.log("persistActiveLayout failed: " + error);
        }
    }

    // Briefly show the zone overlay after a keyboard layout switch so the change
    // is visible even when no window is being dragged.
    function flashLayoutPreview() {
        root.layoutPreviewActive = true;
        overlay.showOverlay();
        layoutPreviewTimer.restart();
    }

    // KWin 6.6.6 re-applies the interactive-move geometry when the client
    // commits after a drag ends ("snap and confine interactive move geometry
    // when processing xdg-toplevel commits"), silently undoing a snap set
    // inside the drag-finished handler. Re-assert the zone rect once the move
    // transaction has settled.
    property var pendingSnaps: []

    Timer {
        id: snapSettleTimer
        interval: 80
        repeat: false
        onTriggered: {
            for (let i = 0; i < root.pendingSnaps.length; i++) {
                const entry = root.pendingSnaps[i];
                try {
                    entry.window.frameGeometry = entry.rect;
                } catch (error) {
                    root.log("snap re-assert failed: " + error);
                }
            }
            root.pendingSnaps = [];
        }
    }

    // A newly-appeared window's final geometry / maximize state can settle a
    // beat after windowAdded, so the fill-the-screen check for macsimize is
    // deferred briefly rather than run at the instant of creation.
    property var pendingMacsimize: []

    Timer {
        id: desktopPruneTimer
        interval: 200
        repeat: false
        onTriggered: root.pruneEmptyDesktops()
    }

    Timer {
        id: macsimizeSettleTimer
        interval: 150
        repeat: false
        onTriggered: {
            const pending = root.pendingMacsimize;
            root.pendingMacsimize = [];
            for (let i = 0; i < pending.length; i++)
                root.macsimizeIfFillingScreen(pending[i]);
        }
    }

    Timer {
        id: layoutPreviewTimer
        interval: 1100
        repeat: false
        onTriggered: {
            root.layoutPreviewActive = false;
            if (!root.moving)
                overlay.hideOverlay();
        }
    }

    function zoneRect(zone, area) {
        // The overlay/hit-testing always operate on the screen being dragged on.
        return root.zoneRectForLayout(root.layoutForScreen(activeScreen), zone, area);
    }

    function zoneRectForLayout(layout, zone, area) {
        const padding = Math.max(0, settings.outer_padding || 0) + Math.max(0, layout.padding || 0);
        const gap = Math.max(0, settings.gap || 0);
        const usableX = area.x + padding;
        const usableY = area.y + padding;
        const usableWidth = Math.max(1, area.width - padding * 2);
        const usableHeight = Math.max(1, area.height - padding * 2);
        return Qt.rect(
            Math.round(usableX + usableWidth * zone.x + gap / 2),
            Math.round(usableY + usableHeight * zone.y + gap / 2),
            Math.max(1, Math.round(usableWidth * zone.width - gap)),
            Math.max(1, Math.round(usableHeight * zone.height - gap))
        );
    }

    function contains(rect, point) {
        return point.x >= rect.x && point.x <= rect.x + rect.width && point.y >= rect.y && point.y <= rect.y + rect.height;
    }

    // ----------------------------------------------------------------------
    // KWin native tiling integration.
    //
    // Rather than fight KWin's built-in Shift+drag tiling (which has no
    // off-switch), we push the active FanzyZones layout *into* KWin's custom
    // tiles for every screen. Dragging a window with Shift then snaps into our
    // zones using KWin's own overlay and multi-window edge resizing.
    //
    // KWin tiles are a recursive split tree (guillotine cuts), so we decompose
    // the layout's zones into nested column/row slices and replay them with the
    // scriptable tile API: tile.split(direction), tile.relativeGeometry (parent
    // relative), tile.remove(). Split directions strictly alternate because we
    // slice maximally at each level, so split() never flattens unexpectedly.
    // ----------------------------------------------------------------------
    readonly property real tileEps: 0.001
    // "modifier" mode delegates the drag to KWin's native Shift+drag tiling.
    // "auto" runs FanzyZones' overlay on any drag; "distance" arms it when the
    // cursor is dragged near the top edge (KWin scripts can't read held
    // modifiers, so distance is the on-demand trigger).
    readonly property bool useKwinNativeTiling: settings.snap_mode === "modifier"
    // Set true once a "distance" drag reaches the trigger area; stays armed for
    // the rest of that drag. prevInBand tracks the previous step so we only arm
    // on the transition into the band.
    property bool dragTriggered: false
    property bool prevInBand: false

    function tileScreens() {
        if (Workspace.screens && Workspace.screens.length > 0)
            return Workspace.screens;
        if (Workspace.activeScreen)
            return [Workspace.activeScreen];
        return [];
    }

    function clearTile(tile) {
        let guard = 0;
        while (tile.tiles.length > 0 && guard++ < 256) {
            const child = tile.tiles[tile.tiles.length - 1];
            if (child.tiles.length > 0)
                root.clearTile(child);
            if (child.canBeRemoved)
                child.remove();
            else
                break;
        }
    }

    // Interior positions along `axis` ('x'|'y') that cleanly cut every zone in
    // [lo, hi] without slicing through any zone's interior.
    function tileCleanCuts(zones, lo, hi, axis) {
        const edges = {};
        for (let i = 0; i < zones.length; i++) {
            const z = zones[i];
            const a = axis === 'x' ? z.x : z.y;
            const b = axis === 'x' ? z.x + z.width : z.y + z.height;
            if (a > lo + tileEps && a < hi - tileEps)
                edges[a.toFixed(5)] = a;
            if (b > lo + tileEps && b < hi - tileEps)
                edges[b.toFixed(5)] = b;
        }
        const cuts = [];
        for (const key in edges) {
            const c = edges[key];
            let straddle = false;
            for (let j = 0; j < zones.length; j++) {
                const zz = zones[j];
                const za = axis === 'x' ? zz.x : zz.y;
                const zb = axis === 'x' ? zz.x + zz.width : zz.y + zz.height;
                if (za < c - tileEps && c < zb - tileEps) {
                    straddle = true;
                    break;
                }
            }
            if (!straddle)
                cuts.push(c);
        }
        cuts.sort(function(p, q) { return p - q; });
        return cuts;
    }

    // Partition zones into slices along `axis`; returns [{rect, zones}, ...] or
    // null when no clean cut exists in that direction.
    function tileSlice(zones, box, axis) {
        const lo = axis === 'x' ? box.x : box.y;
        const hi = axis === 'x' ? box.x + box.w : box.y + box.h;
        const cuts = root.tileCleanCuts(zones, lo, hi, axis);
        if (cuts.length === 0)
            return null;
        const bounds = [lo].concat(cuts).concat([hi]);
        const parts = [];
        for (let i = 0; i < bounds.length - 1; i++) {
            const a = bounds[i];
            const b = bounds[i + 1];
            const sub = [];
            for (let j = 0; j < zones.length; j++) {
                const z = zones[j];
                const mid = axis === 'x' ? z.x + z.width / 2 : z.y + z.height / 2;
                if (mid > a - tileEps && mid < b + tileEps)
                    sub.push(z);
            }
            const rect = axis === 'x'
                ? { "x": a, "y": box.y, "w": b - a, "h": box.h }
                : { "x": box.x, "y": a, "w": box.w, "h": b - a };
            parts.push({ "rect": rect, "zones": sub });
        }
        return parts;
    }

    // KWin insets every tile by `padding` on all sides, so the gap between two
    // adjacent tiles is 2*padding. Map the FanzyZones gap onto it (gap=0 → tiles
    // flush to each other and the screen edge). KWin's default tile padding is
    // 4px, which is why zones showed gaps even with our gap at 0.
    function tilePadding() {
        return Math.max(0, (settings.gap || 0) / 2);
    }

    // Collect the leaf tiles of a KWin tile tree.
    function tileLeaves(tile, out) {
        if (tile.tiles.length === 0) {
            out.push(tile);
            return;
        }
        for (let i = 0; i < tile.tiles.length; i++)
            root.tileLeaves(tile.tiles[i], out);
    }

    // The leaf boxes (screen-relative, 0..1) that tileBuild would produce for
    // `zones`: the guillotine slices, bottoming out where slicing stops.
    function tileTargetLeaves(zones, box, out) {
        if (zones.length <= 1) {
            out.push(box);
            return;
        }
        let parts = root.tileSlice(zones, box, 'x');
        if (!(parts && parts.length >= 2))
            parts = root.tileSlice(zones, box, 'y');
        if (!parts || parts.length < 2) {
            out.push(box);
            return;
        }
        for (let i = 0; i < parts.length; i++)
            root.tileTargetLeaves(parts[i].zones, parts[i].rect, out);
    }

    // Tight enough that a dragged tile edge (a few pixels even on an ultrawide)
    // counts as drift; KWin round-trips geometry as doubles, so exact zones match.
    function tileBoxMatchesLeaf(box, leaf) {
        const g = leaf.relativeGeometry;
        return Math.abs(g.x - box.x) < tileEps && Math.abs(g.y - box.y) < tileEps
            && Math.abs(g.width - box.w) < tileEps && Math.abs(g.height - box.h) < tileEps;
    }

    function tilePaddingMatches(tile, pad) {
        if (Math.abs(tile.padding - pad) > tileEps)
            return false;
        for (let i = 0; i < tile.tiles.length; i++) {
            if (!root.tilePaddingMatches(tile.tiles[i], pad))
                return false;
        }
        return true;
    }

    function tileSetPadding(tile, pad) {
        tile.padding = pad;
        for (let i = 0; i < tile.tiles.length; i++)
            root.tileSetPadding(tile.tiles[i], pad);
    }

    // Like tileBuild, but for a tree that already has the right shape and only
    // drifted in geometry (e.g. someone dragged the edge between two tiled
    // windows). Moving tiles in place keeps their windows attached, where a
    // rebuild would bounce them through the full-screen root tile. Returns
    // false when the shape differs and a rebuild is needed.
    function tileReshape(tile, zones, box) {
        if (zones.length <= 1)
            return tile.tiles.length === 0;
        let parts = root.tileSlice(zones, box, 'x');
        if (!(parts && parts.length >= 2))
            parts = root.tileSlice(zones, box, 'y');
        if (!parts || parts.length < 2)
            return tile.tiles.length === 0;
        if (tile.tiles.length !== parts.length)
            return false;
        for (let i = 0; i < parts.length; i++)
            tile.tiles[i].relativeGeometry = Qt.rect(
                parts[i].rect.x, parts[i].rect.y, parts[i].rect.w, parts[i].rect.h);
        for (let k = 0; k < parts.length; k++) {
            if (!root.tileReshape(tile.tiles[k], parts[k].zones, parts[k].rect))
                return false;
        }
        return true;
    }

    function tileLeafAt(leaves, cx, cy) {
        for (let i = 0; i < leaves.length; i++) {
            const g = leaves[i].relativeGeometry;
            if (cx >= g.x && cx <= g.x + g.width && cy >= g.y && cy <= g.y + g.height)
                return leaves[i];
        }
        return null;
    }

    // Snapshot every window attached to the tree before a rebuild. Windows on
    // leaf tiles were deliberately snapped there; windows on branch tiles were
    // stranded by an earlier teardown (KWin re-homes windows from removed
    // tiles into the root tile, which spans the whole screen).
    function tileCollectWindows(tile, out) {
        const wins = tile.windows;
        const isLeaf = tile.tiles.length === 0;
        const g = tile.relativeGeometry;
        for (let i = 0; wins && i < wins.length; i++) {
            out.push({
                "window": wins[i],
                "leaf": isLeaf,
                "centerX": g.x + g.width / 2,
                "centerY": g.y + g.height / 2,
                "geometry": Qt.rect(
                    wins[i].frameGeometry.x, wins[i].frameGeometry.y,
                    wins[i].frameGeometry.width, wins[i].frameGeometry.height)
            });
        }
        for (let i = 0; i < tile.tiles.length; i++)
            root.tileCollectWindows(tile.tiles[i], out);
    }

    // Windows sitting on a branch tile follow that tile's geometry, so every
    // display sleep/wake blows them up to the root tile's full-screen rect.
    // Untile them in place; their current geometry is left alone.
    function healOrphanedTileWindows(tile) {
        if (tile.tiles.length === 0)
            return;
        const wins = tile.windows;
        for (let i = 0; wins && i < wins.length; i++) {
            try {
                wins[i].tile = null;
            } catch (error) {
                root.log("could not untile orphaned window: " + error);
            }
        }
        for (let i = 0; i < tile.tiles.length; i++)
            root.healOrphanedTileWindows(tile.tiles[i]);
    }

    // Recursively build `zones` (which tile `box`, in 0..1 screen coords) into
    // `tile`, which currently is a single leaf covering `box`.
    function tileBuild(tile, zones, box) {
        if (zones.length <= 1)
            return;
        // Prefer vertical cuts (columns) then horizontal (rows). KWin layout
        // direction: 1 = Horizontal (columns), 2 = Vertical (rows).
        let parts = root.tileSlice(zones, box, 'x');
        let dir = 1;
        if (!(parts && parts.length >= 2)) {
            parts = root.tileSlice(zones, box, 'y');
            dir = 2;
        }
        if (!parts || parts.length < 2)
            return; // non-guillotine remainder: leave as a single tile
        tile.split(dir);
        while (tile.tiles.length < parts.length)
            tile.tiles[tile.tiles.length - 1].split(dir);
        const pad = root.tilePadding();
        for (let i = 0; i < parts.length && i < tile.tiles.length; i++) {
            // Tile.relativeGeometry is normalized to the screen, not the
            // parent tile, and the slice rects are already in screen units.
            tile.tiles[i].relativeGeometry = Qt.rect(
                parts[i].rect.x, parts[i].rect.y, parts[i].rect.w, parts[i].rect.h);
            tile.tiles[i].padding = pad;
        }
        for (let k = 0; k < parts.length && k < tile.tiles.length; k++)
            root.tileBuild(tile.tiles[k], parts[k].zones, parts[k].rect);
    }

    // The scoped-layout key for a specific screen and desktop (mirrors
    // layoutKey() for an arbitrary output/desktop, so each tile tree can
    // resolve its own layout).
    function tileScreenKey(screen, desktop) {
        const parts = [];
        if (settings.track_layout_per_screen && screen && screen.name)
            parts.push(screen.name);
        if (settings.track_layout_per_desktop && desktop)
            parts.push(desktop.id || desktop.name);
        return parts.join(":");
    }

    // The layout that should tile a given screen. With per-screen tracking each
    // monitor keeps its own layout (like FancyZones); otherwise every monitor
    // shares the active layout.
    // Index of the layout a screen should use: its per-display assignment (by
    // screen name -> layout id, matching the menu's picker) if any, else the
    // global active layout. Used so the overlay/snap on each monitor matches the
    // tiles synced to it.
    function layoutIndexForScreen(screen, desktop) {
        if (screen && screen.name && settings.display_layouts) {
            const assignedId = settings.display_layouts[screen.name];
            if (assignedId) {
                for (let i = 0; i < settings.layouts.length; i++) {
                    if (settings.layouts[i].id === assignedId)
                        return i;
                }
            }
        }
        // Another desktop's tiles: read its scoped choice without seeding it.
        if (desktop && desktop !== Workspace.currentDesktop && settings.track_layout_per_desktop) {
            const scoped = root.scopedLayouts[root.tileScreenKey(screen, desktop)];
            return scoped !== undefined ? scoped : root.currentLayout;
        }
        return root.activeLayoutIndex();
    }

    function layoutForScreen(screen, desktop) {
        return settings.layouts ? settings.layouts[root.layoutIndexForScreen(screen, desktop)] : undefined;
    }

    // KWin (6.3+) keeps a separate custom-tile tree per screen *and* virtual
    // desktop, and only the current desktop's tree is reachable through the
    // old tilingForScreen() API. Every tree must carry our layout, or Shift+drag
    // on any other desktop (including ones we create for dynamic workspaces and
    // macsimize, which start with KWin's default 25/50/25 split) snaps into
    // zones FanzyZones doesn't know about.
    function rootTilesForScreen(screen) {
        const out = [];
        if (Workspace.rootTile && Workspace.desktops) {
            const desktops = Workspace.desktops;
            for (let d = 0; d < desktops.length; d++) {
                const tile = Workspace.rootTile(screen, desktops[d]);
                if (tile)
                    out.push({ "tile": tile, "desktop": desktops[d] });
            }
            return out;
        }
        const tm = Workspace.tilingForScreen(screen);
        if (tm && tm.rootTile)
            out.push({ "tile": tm.rootTile, "desktop": Workspace.currentDesktop });
        return out;
    }

    // Root tiles whose edits we listen for. KWin edits a tree when the shared
    // edge between tiled windows is dragged or the Meta+T editor is used;
    // FanzyZones' layout is the single source of truth, so those edits are
    // reverted (see tileDriftTimer).
    property var watchedRootTiles: []
    property bool syncingTiles: false

    function watchRootTile(tile) {
        if (root.watchedRootTiles.indexOf(tile) !== -1)
            return;
        const onEdit = function() {
            if (root && !root.syncingTiles)
                tileDriftTimer.restart();
        };
        if (tile.layoutModified)
            tile.layoutModified.connect(onEdit);
        if (tile.paddingChanged)
            tile.paddingChanged.connect(onEdit);
    }

    // Wait for the edit to finish: reverting mid-drag would fight the pointer.
    Timer {
        id: tileDriftTimer
        interval: 250
        repeat: false
        onTriggered: {
            const active = Workspace.activeWindow;
            if (active && (active.move || active.resize)) {
                restart();
                return;
            }
            root.log("KWin tiles were edited outside FanzyZones; restoring layout");
            root.syncKwinTiles();
        }
    }

    // Push each screen's layout into KWin's custom tiles so that KWin's native
    // Shift+drag tiling snaps into our zones. Every connected monitor and every
    // virtual desktop is tiled, and with per-screen tracking each monitor gets
    // its own layout.
    function syncKwinTiles() {
        if (settings.nested_enabled)
            return;
        const screens = root.tileScreens();
        const watched = [];
        root.syncingTiles = true;
        for (let s = 0; s < screens.length; s++) {
            let tiles = [];
            try {
                tiles = root.rootTilesForScreen(screens[s]);
            } catch (error) {
                root.log("could not list tiles for screen " + s + ": " + error);
            }
            for (let t = 0; t < tiles.length; t++) {
                try {
                    root.syncRootTile(screens[s], tiles[t].desktop, tiles[t].tile);
                } catch (error) {
                    root.log("syncKwinTiles failed for screen " + s + ": " + error);
                }
                root.watchRootTile(tiles[t].tile);
                watched.push(tiles[t].tile);
            }
        }
        root.syncingTiles = false;
        // Only live trees: trees of removed desktops are deleted by KWin.
        root.watchedRootTiles = watched;
    }

    function syncRootTile(screen, desktop, rootTile) {
        const layout = root.layoutForScreen(screen, desktop);
        if (!layout || !layout.zones || layout.zones.length === 0)
            return;
        const pad = root.tilePadding();

        const target = [];
        root.tileTargetLeaves(layout.zones, { "x": 0, "y": 0, "w": 1, "h": 1 }, target);

        // Tearing tiles down re-homes their windows into the root tile (full
        // screen), so a rebuild must only happen when the tree actually
        // changed. This runs on every screensChanged — which fires on every
        // display sleep/wake — so the match check is what keeps snapped
        // windows from exploding to full screen on lock or idle.
        if (!root.rootTileMatches(rootTile, target)) {
            // Same shape, drifted edges: move the tiles back in place.
            if (!(root.tileReshape(rootTile, layout.zones, { "x": 0, "y": 0, "w": 1, "h": 1 })
                    && root.rootTileMatches(rootTile, target)))
                root.rebuildRootTile(rootTile, layout.zones);
        }
        if (!root.tilePaddingMatches(rootTile, pad))
            root.tileSetPadding(rootTile, pad);
        root.healOrphanedTileWindows(rootTile);
    }

    function rootTileMatches(rootTile, target) {
        const leaves = [];
        root.tileLeaves(rootTile, leaves);
        if (leaves.length !== target.length)
            return false;
        for (let i = 0; i < target.length; i++) {
            let found = false;
            for (let j = 0; j < leaves.length && !found; j++)
                found = root.tileBoxMatchesLeaf(target[i], leaves[j]);
            if (!found)
                return false;
        }
        return true;
    }

    function rebuildRootTile(rootTile, zones) {
        const tiledWindows = [];
        root.tileCollectWindows(rootTile, tiledWindows);

        root.clearTile(rootTile);
        rootTile.padding = root.tilePadding();
        root.tileBuild(rootTile, zones, { "x": 0, "y": 0, "w": 1, "h": 1 });

        // Re-home the windows the teardown displaced: deliberately tiled
        // windows go into the new leaf covering their old spot; windows that
        // were already stranded on a branch tile are untiled and put back.
        const newLeaves = [];
        root.tileLeaves(rootTile, newLeaves);
        for (let i = 0; i < tiledWindows.length; i++) {
            const entry = tiledWindows[i];
            try {
                if (entry.leaf) {
                    const leaf = root.tileLeafAt(newLeaves, entry.centerX, entry.centerY);
                    entry.window.tile = leaf;
                    if (!leaf)
                        entry.window.frameGeometry = entry.geometry;
                } else {
                    entry.window.tile = null;
                    entry.window.frameGeometry = entry.geometry;
                }
            } catch (error) {
                root.log("could not re-home tiled window: " + error);
            }
        }
    }

    function modifierMask(name) {
        if (name === "shift")
            return Qt.ShiftModifier;
        if (name === "control")
            return Qt.ControlModifier;
        if (name === "alt")
            return Qt.AltModifier;
        if (name === "meta")
            return Qt.MetaModifier;
        return 0;
    }

    function modifiersSatisfied() {
        if (settings.snap_mode === "auto")
            return true;
        if (!settings.modifiers || settings.modifiers.length === 0)
            return false;
        for (let i = 0; i < settings.modifiers.length; i++) {
            const mask = modifierMask(settings.modifiers[i]);
            if (mask !== 0 && (Qt.keyboardModifiers & mask) !== mask)
                return false;
        }
        return true;
    }

    function snapActiveWindowToZone(index) {
        if (settings.nested_enabled) return;
        root.moveClientToZone(root.targetWindow(), index);
    }

    function moveClientToZone(client, index) {
        // Snap into the layout of the screen the window is on.
        return root.moveClientToLayoutZone(client, root.layoutIndexForScreen(client ? client.screen : null), index);
    }

    function moveClientToLayoutZone(client, layoutIndex, index) {
        if (root.isSkippedWindow(client))
            return false;
        const layout = settings.layouts[layoutIndex];
        if (!layout || index < 0 || index >= layout.zones.length)
            return false;
        root.refreshArea(client);
        const rect = root.zoneRectForLayout(layout, layout.zones[index], activeArea);
        if (client.setMaximize)
            client.setMaximize(false, false);
        // A window still assigned to a KWin tile gets yanked back to the
        // tile's geometry; release it before positioning.
        try {
            if (client.tile)
                client.tile = null;
        } catch (error) {
            root.log("could not untile before snap: " + error);
        }
        client.frameGeometry = rect;
        root.pendingSnaps.push({ "window": client, "rect": rect });
        snapSettleTimer.restart();
        client.fanzyZone = index;
        client.fanzyLayout = layoutIndex;
        client.fanzyDesktop = Workspace.currentDesktop;
        return true;
    }

    function nearestZoneIndex(client) {
        if (root.isSkippedWindow(client))
            return -1;
        root.refreshArea(client);
        const layout = root.layoutForScreen(activeScreen);
        const center = Qt.point(
            client.frameGeometry.x + client.frameGeometry.width / 2,
            client.frameGeometry.y + client.frameGeometry.height / 2
        );
        let best = -1;
        let bestDistance = Number.POSITIVE_INFINITY;
        for (let i = 0; i < layout.zones.length; i++) {
            const rect = root.zoneRect(layout.zones[i], activeArea);
            const dx = rect.x + rect.width / 2 - center.x;
            const dy = rect.y + rect.height / 2 - center.y;
            const distance = Math.sqrt(dx * dx + dy * dy);
            if (distance < bestDistance) {
                best = i;
                bestDistance = distance;
            }
        }
        return best;
    }

    function snapClientToClosestZone(client) {
        if (settings.nested_enabled) return;
        const index = root.nearestZoneIndex(client);
        if (index >= 0)
            return root.moveClientToZone(client, index);
        return false;
    }

    function cycleActiveWindow(delta) {
        const client = root.targetWindow();
        if (root.isSkippedWindow(client))
            return;
        const screenIndex = root.layoutIndexForScreen(client ? client.screen : null);
        const layout = settings.layouts[screenIndex];
        let current = client.fanzyLayout === screenIndex ? client.fanzyZone : root.nearestZoneIndex(client);
        if (current < 0)
            current = 0;
        const target = (current + delta + layout.zones.length) % layout.zones.length;
        root.moveClientToZone(client, target);
    }

    function snapAllWindows() {
        if (settings.nested_enabled) return;
        const all = root.windows();
        for (let i = 0; i < all.length; i++)
            root.snapClientToClosestZone(all[i]);
    }

    // KWin's script API has no writeConfig, so a processed action cannot be
    // cleared from kwinrc; the daemon stamps each action with a nonce and we
    // skip any nonce we have already run.
    property var lastActionNonce: null

    function processPendingAction() {
        let action = {};
        try {
            action = JSON.parse(KWin.readConfig("pendingActionJson", "{}"));
        } catch (error) {
            print("FanzyZones KDE: could not parse pendingActionJson: " + error);
            return;
        }

        if (!action || !action.action)
            return;
        if (action.nonce !== undefined) {
            if (action.nonce === root.lastActionNonce)
                return;
            root.lastActionNonce = action.nonce;
        }

        if (action.action === "reloadSettings") {
            root.loadSettings();
            root.syncKwinTiles();
        } else if (action.action === "setLayout") {
            root.setActiveLayout(action.layout || 0);
            root.syncKwinTiles();
        } else if (action.action === "applyLayout") {
            // Daemon-driven layout switch: it already persisted the choice, so
            // unlike switchLayout() this must not write back.
            root.setActiveLayout(action.layout || 0);
            root.syncKwinTiles();
            root.flashLayoutPreview();
        } else if (action.action === "snap") {
            root.moveClientToLayoutZone(root.targetWindow(), action.layout || 0, action.zone || 0);
        } else if (action.action === "snapZone") {
            root.snapActiveWindowToZone(action.zone || 0);
        } else if (action.action === "useLayout") {
            root.switchLayout(action.layout || 0);
        } else if (action.action === "nextLayout") {
            root.cycleLayout(1);
        } else if (action.action === "prevLayout") {
            root.cycleLayout(-1);
        } else if (action.action === "nextZone") {
            root.cycleActiveWindow(1);
        } else if (action.action === "prevZone") {
            root.cycleActiveWindow(-1);
        } else if (action.action === "snapFocused") {
            root.snapClientToClosestZone(root.targetWindow());
        } else if (action.action === "snapAll") {
            root.snapAllWindows();
        } else if (action.action === "toggleOverlay") {
            if (root.moving)
                root.overlayForced = !root.overlayForced;
        }
    }

    function refreshOverlayVisibility() {
        root.updateHighlightedZone();
        if (settings.snap_mode === "modifier")
            overlayContent.visible = root.modifiersSatisfied() || overlayForced;
    }

    // In distance mode the overlay arms once the cursor is dragged within
    // snap_trigger_distance of the top edge of the active screen.
    function nearTrigger() {
        const dist = Math.max(1, settings.snap_trigger_distance || 100);
        return (Workspace.cursorPos.y - activeArea.y) <= dist;
    }

    function updateHighlightedZone() {
        if (!movingWindow)
            return;
        root.refreshArea(movingWindow);
        // Arm only when the cursor crosses INTO the top band (so grabbing a
        // window already near the top doesn't auto-arm); stays armed afterward.
        if (settings.snap_mode === "distance") {
            const inBand = root.nearTrigger();
            if (inBand && !root.prevInBand)
                root.dragTriggered = true;
            root.prevInBand = inBand;
        }
        highlightedZone = -1;
        const cursor = Workspace.cursorPos;
        const layout = root.layoutForScreen(activeScreen);
        const selectorHeight = 86;

        if (settings.enable_zone_selector && cursor.y >= activeArea.y && cursor.y <= activeArea.y + selectorHeight) {
            const layoutWidth = activeArea.width / Math.max(1, settings.layouts.length);
            const layoutIndex = Math.min(settings.layouts.length - 1, Math.max(0, Math.floor((cursor.x - activeArea.x) / layoutWidth)));
            root.setActiveLayout(layoutIndex);
            const selectedLayout = root.activeLayout();
            const localX = cursor.x - activeArea.x - layoutWidth * layoutIndex;
            for (let i = 0; i < selectedLayout.zones.length; i++) {
                const z = selectedLayout.zones[i];
                const mini = Qt.rect(
                    activeArea.x + layoutWidth * layoutIndex + z.x * layoutWidth,
                    activeArea.y + 24 + z.y * 56,
                    Math.max(1, z.width * layoutWidth),
                    Math.max(1, z.height * 56)
                );
                if (root.contains(mini, cursor)) {
                    highlightedZone = i;
                    return;
                }
            }
            if (localX >= 0)
                highlightedZone = root.nearestZoneIndex(movingWindow);
            return;
        }

        for (let i = 0; i < layout.zones.length; i++) {
            const rect = root.zoneRect(layout.zones[i], activeArea);
            if (root.contains(rect, cursor)) {
                highlightedZone = i;
                return;
            }
        }

        if (settings.enable_edge_snapping) {
            const d = 24;
            if (cursor.x <= activeArea.x + d || cursor.x >= activeArea.x + activeArea.width - d ||
                cursor.y <= activeArea.y + d || cursor.y >= activeArea.y + activeArea.height - d) {
                highlightedZone = root.nearestZoneIndex(movingWindow);
            }
        }
    }

    function saveOriginalGeometry(client) {
        if (!settings.remember_window_geometries || !client)
            return;
        const id = root.windowId(client);
        if (!savedWindows[id])
            savedWindows[id] = {};
        if (client.fanzyZone === undefined || client.fanzyZone < 0) {
            savedWindows[id].oldGeometry = {
                "x": client.frameGeometry.x,
                "y": client.frameGeometry.y,
                "width": client.frameGeometry.width,
                "height": client.frameGeometry.height
            };
        }
    }

    function connectWindow(client) {
        if (!client || connectedWindows[root.windowId(client)])
            return;
        connectedWindows[root.windowId(client)] = true;

        if (client.onInteractiveMoveResizeStarted) {
            client.onInteractiveMoveResizeStarted.connect(function() {
                if (!root)
                    return;
                // Drag-snapping is delegated to KWin's native tiling (Shift+drag
                // into the tiles we sync from the active layout), so FanzyZones
                // no longer drives its own drag overlay or snap-on-release.
                if (root.useKwinNativeTiling)
                    return;
                if (root.isSkippedWindow(client) || !client.move)
                    return;
                root.moving = true;
                root.moved = false;
                root.dragTriggered = false;
                root.movingWindow = client;
                root.highlightedZone = -1;
                root.saveOriginalGeometry(client);
                root.refreshArea(client);
                root.prevInBand = root.nearTrigger();
                overlay.showOverlay();
            });
            client.onInteractiveMoveResizeStepped.connect(function() {
                if (!root)
                    return;
                if (root.moving && root.movingWindow === client) {
                    root.moved = true;
                    root.refreshOverlayVisibility();
                }
            });
            client.onInteractiveMoveResizeFinished.connect(function() {
                if (!root)
                    return;
                if (root.moving && root.movingWindow === client && root.moved && (root.modifiersSatisfied() || root.overlayForced || root.dragTriggered) && root.highlightedZone >= 0)
                    root.moveClientToZone(client, root.highlightedZone);
                root.moving = false;
                root.moved = false;
                root.overlayForced = false;
                root.movingWindow = null;
                root.highlightedZone = -1;
                overlay.hideOverlay();
            });
        }

        if (client.onFullScreenChanged) {
            client.onFullScreenChanged.connect(function() {
                if (!root)
                    return;
                root.handleFullscreenChanged(client);
            });
        }
        if (client.maximizedAboutToChange) {
            client.maximizedAboutToChange.connect(function(mode) {
                if (!root)
                    return;
                root.handleMaximizedChanged(client, mode);
            });
        }
        if (client.minimizedChanged) {
            client.minimizedChanged.connect(function() {
                if (!root)
                    return;
                root.handleMinimizedChanged(client);
            });
        }
        if (client.captionChanged) {
            client.captionChanged.connect(function() {
                if (!root)
                    return;
                root.renameManagedDesktop(client);
            });
        }
        if (client.desktopsChanged) {
            client.desktopsChanged.connect(function() {
                if (!root)
                    return;
                root.ensureTrailingEmptyDesktop(client);
                root.scheduleDesktopPrune();
            });
        }
        if (client.closed) {
            client.closed.connect(function() {
                if (!root)
                    return;
                root.restoreMacsimizedWindow(client);
                delete root.connectedWindows[root.windowId(client)];
                delete root.savedWindows[root.windowId(client)];
                root.scheduleDesktopPrune();
            });
        }
    }

    function desktopIndex(desktop) {
        if (!desktop)
            return -1;
        return Workspace.desktops.indexOf(desktop);
    }

    function clientOnDesktop(client, desktop) {
        return client && client.desktops && client.desktops.indexOf(desktop) !== -1;
    }

    function desktopHasWindows(desktop) {
        const all = root.windows();
        for (let i = 0; i < all.length; i++) {
            const client = all[i];
            if (root.clientOnDesktop(client, desktop) && !client.skipPager && !client.onAllDesktops)
                return true;
        }
        return false;
    }

    function ensureTrailingEmptyDesktop(client) {
        if (settings.nested_enabled)
            return;
        if (!settings.dynamic_workspaces || !Workspace.desktops || Workspace.desktops.length === 0)
            return;
        const last = Workspace.desktops[Workspace.desktops.length - 1];
        if (client && root.clientOnDesktop(client, last) && !client.skipPager)
            Workspace.createDesktop(Workspace.desktops.length, "Desktop " + (Workspace.desktops.length + 1));
        else if (root.desktopHasWindows(last))
            Workspace.createDesktop(Workspace.desktops.length, "Desktop " + (Workspace.desktops.length + 1));
    }

    // Enforce "exactly one blank desktop, at the end". The trailing run of
    // empty desktops collapses to one — the current desktop if you're standing
    // in that run (so we never yank the view), otherwise the last. Empty
    // desktops elsewhere are removed too unless keep_empty_middle_desktops,
    // except the current one (it goes once you leave) and the first.
    function pruneEmptyDesktops() {
        if (settings.nested_enabled)
            return;
        if (!settings.dynamic_workspaces || !Workspace.desktops || Workspace.desktops.length === 0)
            return;
        const desktops = Workspace.desktops.slice(0);
        const current = Workspace.currentDesktop;
        let runStart = desktops.length;
        while (runStart > 0 && !root.desktopHasWindows(desktops[runStart - 1]))
            runStart--;
        const remove = [];
        if (runStart < desktops.length) {
            const run = desktops.slice(runStart);
            const keep = run.indexOf(current) !== -1 ? current : run[run.length - 1];
            for (let i = 0; i < run.length; i++) {
                if (run[i] !== keep)
                    remove.push(run[i]);
            }
        }
        if (!settings.keep_empty_middle_desktops) {
            for (let i = 1; i < runStart; i++) {
                const desktop = desktops[i];
                if (desktop !== current && !root.desktopHasWindows(desktop))
                    remove.push(desktop);
            }
        }
        for (let i = 0; i < remove.length; i++) {
            // Desktops held for a macsimized window are cleaned up by
            // restoreMacsimizedWindow; don't pull them out from under it.
            if (root.managedDesktopIndex(remove[i]) >= 0)
                continue;
            Workspace.removeDesktop(remove[i]);
        }
        root.ensureTrailingEmptyDesktop(null);
    }

    // Window closes, desktop moves and desktop switches arrive mid-transition
    // (e.g. macsimize creates a desktop, then moves the window onto it), so
    // tidy once things settle instead of inside the signal handler.
    function scheduleDesktopPrune() {
        desktopPruneTimer.restart();
    }

    function managedDesktopIndex(desktop) {
        for (let i = 0; i < managedDesktops.length; i++) {
            if (managedDesktops[i] === desktop)
                return i;
        }
        return -1;
    }

    // Whether a window is sized to fill its screen's work area (the maximize
    // area, which already excludes the panel/taskbar). Catches apps that fill
    // the screen without setting the fullscreen or maximized flag.
    function coversWorkArea(client) {
        if (!client)
            return false;
        let area;
        try {
            area = Workspace.clientArea(KWin.MaximizeArea,
                client.screen ? client.screen : Workspace.activeScreen,
                Workspace.currentDesktop);
        } catch (error) {
            return false;
        }
        if (!area || area.width < 1 || area.height < 1)
            return false;
        const g = client.frameGeometry;
        const tol = 2;
        return Math.abs(g.x - area.x) <= tol && Math.abs(g.y - area.y) <= tol
            && Math.abs(g.width - area.width) <= tol && Math.abs(g.height - area.height) <= tol;
    }

    // A window can appear already occupying the whole screen — fullscreen,
    // maximized, or merely sized to fill the work area with no flag set. Some
    // apps (e.g. Jellyfin) restore that state at launch without ever emitting
    // a fullscreen/maximize *change*, so the change handlers never fire and
    // the window is left on the current desktop. Give it the same
    // move-to-its-own-desktop treatment on appearance.
    function macsimizeIfFillingScreen(client) {
        if (!client || root.isSkippedWindow(client))
            return;
        const saved = savedWindows[root.windowId(client)];
        if (saved && saved.macsimized)
            return;
        if (client.fullScreen || client.maximizeMode === 3 || root.coversWorkArea(client)) {
            root.log("macsimize on appearance: " + windowClass(client)
                + " fullScreen=" + client.fullScreen + " maximizeMode=" + client.maximizeMode
                + " coversWorkArea=" + root.coversWorkArea(client));
            root.createDesktopForWindow(client);
        }
    }

    function createDesktopForWindow(client) {
        if (root.isSkippedWindow(client))
            return;
        const id = root.windowId(client);
        if (savedWindows[id] && savedWindows[id].macsimized)
            return;
        if (!settings.macsimize_fullscreen && client.fullScreen)
            return;
        if (!settings.macsimize_maximized && !client.fullScreen)
            return;

        const insertAt = settings.macsimize_move_to_last_desktop
            ? Workspace.desktops.length
            : Math.max(1, root.desktopIndex(Workspace.currentDesktop) + 1);
        savedWindows[id] = Object.assign({}, savedWindows[id] || {}, {
            "macsimized": true,
            "desktops": client.desktops ? client.desktops.slice(0) : [Workspace.currentDesktop],
            "resourceClass": windowClass(client)
        });
        Workspace.createDesktop(insertAt, client.caption || "Full Screen");
        const desktop = Workspace.desktops[insertAt];
        managedDesktops.push(desktop);
        client.desktops = [desktop];
        Workspace.currentDesktop = desktop;
    }

    function restoreMacsimizedWindow(client) {
        const id = root.windowId(client);
        const saved = savedWindows[id];
        if (!saved || !saved.macsimized || !client.desktops || client.desktops.length === 0)
            return;
        const managedDesktop = client.desktops[0];
        const original = saved.desktops && saved.desktops.length > 0
            ? saved.desktops
            : [Workspace.desktops[0]];
        // Move the window back to its original desktop(s).
        client.desktops = original;
        // Follow the window back: if the view is still on the maximize desktop
        // we're about to remove, switch to the original desktop first so the
        // user doesn't get stranded on a blank workspace.
        if (original[0] && Workspace.currentDesktop === managedDesktop)
            Workspace.currentDesktop = original[0];
        const idx = root.managedDesktopIndex(managedDesktop);
        if (idx >= 0)
            managedDesktops.splice(idx, 1);
        if (!root.desktopHasWindows(managedDesktop))
            Workspace.removeDesktop(managedDesktop);
        saved.macsimized = false;
    }

    function handleFullscreenChanged(client) {
        if (settings.macsimize_fullscreen && client.fullScreen)
            root.createDesktopForWindow(client);
        else
            root.restoreMacsimizedWindow(client);
    }

    function handleMaximizedChanged(client, mode) {
        const id = root.windowId(client);
        if (!savedWindows[id])
            savedWindows[id] = {};
        savedWindows[id].windowMode = mode;
        if (settings.macsimize_maximized && mode === 3)
            root.createDesktopForWindow(client);
        else if (!client.fullScreen)
            root.restoreMacsimizedWindow(client);
    }

    function handleMinimizedChanged(client) {
        const saved = savedWindows[root.windowId(client)];
        if (!saved || !saved.macsimized)
            return;
        if (client.minimized)
            root.restoreMacsimizedWindow(client);
        else if (saved.windowMode === 3 || client.fullScreen)
            root.createDesktopForWindow(client);
    }

    function renameManagedDesktop(client) {
        const saved = savedWindows[root.windowId(client)];
        if (saved && saved.macsimized && client.desktops && client.desktops.length > 0)
            client.desktops[0].name = client.caption || client.desktops[0].name;
    }

    // isNew distinguishes a genuinely-just-created window (Workspace.windowAdded)
    // from the adoption pass at script load. Only the former is considered for
    // macsimize-on-appearance — otherwise every script reload would yank all
    // already-maximized windows onto fresh desktops.
    function handleNewWindow(client, isNew) {
        if (!client)
            return;
        root.connectWindow(client);
        if (root.isSkippedWindow(client))
            return;

        if (client.transient && client.transientFor) {
            const parentSaved = savedWindows[root.windowId(client.transientFor)];
            if (parentSaved && parentSaved.macsimized) {
                client.desktops = client.transientFor.desktops;
                return;
            }
        }

        if (settings.macsimize_exclusive_desktops && root.managedDesktopIndex(Workspace.currentDesktop) >= 0 &&
            !client.fullScreen && !(client.maximizeMode === 3)) {
            client.desktops = [Workspace.desktops[0]];
            Workspace.currentDesktop = Workspace.desktops[0];
        }

        if (settings.auto_snap_new_windows)
            root.snapClientToClosestZone(client);
        root.ensureTrailingEmptyDesktop(client);

        // Windows born already filling the screen (e.g. Jellyfin restoring its
        // maximized state) emit no fullscreen/maximize change, so defer a check
        // to give them their own desktop once their geometry has settled.
        if (isNew) {
            root.pendingMacsimize.push(client);
            macsimizeSettleTimer.restart();
        }
    }

    Component.onCompleted: {
        root.loadSettings();
        root.syncKwinTiles();
        const all = root.windows();
        for (let i = 0; i < all.length; i++)
            root.handleNewWindow(all[i], false);
        // Seed recency from the window focused at load, then track every focus
        // change so menu-driven snaps target the right window.
        root.markActive(Workspace.activeWindow);
        if (Workspace.windowActivated)
            Workspace.windowActivated.connect(function(client) {
                if (root)
                    root.markActive(client);
            });
        if (Workspace.windowAdded)
            Workspace.windowAdded.connect(function(client) {
                if (!root)
                    return;
                root.handleNewWindow(client, true);
            });
        if (Workspace.windowRemoved)
            Workspace.windowRemoved.connect(function() {
                if (root)
                    root.scheduleDesktopPrune();
            });
        // Rebuild tiles when the screen layout changes (monitor hotplug, scale
        // or resolution change) so newly-present outputs get our zones.
        if (Workspace.screensChanged)
            Workspace.screensChanged.connect(function() {
                if (root)
                    root.syncKwinTiles();
            });
        if (Workspace.virtualScreenSizeChanged)
            Workspace.virtualScreenSizeChanged.connect(function() {
                if (root)
                    root.syncKwinTiles();
            });
        if (Workspace.currentDesktopChanged)
            Workspace.currentDesktopChanged.connect(function(oldDesktop) {
                if (!root)
                    return;
                root.scheduleDesktopPrune();
                // Per-desktop layout tracking can resolve a different layout here.
                root.syncKwinTiles();
            });
        // New desktops get KWin's default tiles, not ours.
        if (Workspace.desktopsChanged)
            Workspace.desktopsChanged.connect(function() {
                if (root)
                    root.syncKwinTiles();
            });
        root.ensureTrailingEmptyDesktop(null);
        root.scheduleDesktopPrune();
        log("loaded with " + settings.layouts.length + " layouts");
    }

    PlasmaCore.Dialog {
        id: overlay

        function showOverlay() {
            root.refreshArea(movingWindow);
            visible = true;
            setWidth(Workspace.virtualScreenSize.width);
            setHeight(Workspace.virtualScreenSize.height);
        }

        function hideOverlay() {
            visible = false;
        }

        title: "FanzyZones KDE Overlay"
        location: PlasmaCore.Types.Desktop
        type: PlasmaCore.Dialog.OnScreenDisplay
        backgroundHints: PlasmaCore.Types.NoBackground
        flags: Qt.BypassWindowManagerHint | Qt.FramelessWindowHint | Qt.Popup
        hideOnWindowDeactivate: false
        outputOnly: true
        visible: false
        opacity: 1
        width: Workspace.virtualScreenSize.width
        height: Workspace.virtualScreenSize.height

        Item {
            id: overlayContent
            // Explicit size: the Dialog derives its size from this mainItem,
            // so anchoring to the (dialog-sized) parent is circular and leaves
            // it 0x0 ("trying to show an empty dialog").
            width: Workspace.virtualScreenSize.width
            height: Workspace.virtualScreenSize.height
            visible: settings.snap_mode === "auto" || root.modifiersSatisfied() || overlayForced || root.dragTriggered || root.layoutPreviewActive

            Repeater {
                model: root.layoutForScreen(activeScreen) ? root.layoutForScreen(activeScreen).zones : []
                delegate: Rectangle {
                    property var rect: root.zoneRect(modelData, activeArea)
                    x: rect.x
                    y: rect.y
                    width: rect.width
                    height: rect.height
                    color: Qt.rgba(settings.highlight_color.red, settings.highlight_color.green, settings.highlight_color.blue, index === highlightedZone ? settings.overlay_opacity : settings.overlay_opacity * 0.32)
                    border.color: Qt.rgba(1, 1, 1, index === highlightedZone ? 0.95 : 0.45)
                    border.width: index === highlightedZone ? 3 : 1

                    PlasmaComponents.Label {
                        anchors.centerIn: parent
                        visible: settings.show_zone_numbers
                        text: index + 1
                        color: "white"
                        font.pixelSize: 28
                        font.bold: true
                    }
                }
            }

            Rectangle {
                id: layoutNameBanner
                visible: root.layoutForScreen(activeScreen) !== undefined
                x: activeArea.x + (activeArea.width - width) / 2
                y: activeArea.y + activeArea.height * 0.14
                width: layoutNameLabel.implicitWidth + 48
                height: layoutNameLabel.implicitHeight + 26
                radius: 10
                color: Qt.rgba(0.04, 0.05, 0.06, 0.82)
                border.color: Qt.rgba(settings.highlight_color.red, settings.highlight_color.green, settings.highlight_color.blue, 0.9)
                border.width: 2

                PlasmaComponents.Label {
                    id: layoutNameLabel
                    anchors.centerIn: parent
                    text: root.layoutForScreen(activeScreen) ? root.layoutForScreen(activeScreen).name : ""
                    color: "white"
                    font.pixelSize: 26
                    font.bold: true
                }
            }

            Rectangle {
                id: selector
                visible: settings.enable_zone_selector && Workspace.cursorPos.y >= activeArea.y && Workspace.cursorPos.y <= activeArea.y + height + 18
                x: activeArea.x
                y: activeArea.y
                width: activeArea.width
                height: 86
                color: Qt.rgba(0.04, 0.05, 0.06, 0.78)
                border.color: Qt.rgba(1, 1, 1, 0.22)

                Repeater {
                    model: settings.layouts
                    delegate: Item {
                        id: layoutDelegate
                        property int layoutIndex: index

                        x: index * selector.width / Math.max(1, settings.layouts.length)
                        y: 0
                        width: selector.width / Math.max(1, settings.layouts.length)
                        height: selector.height

                        PlasmaComponents.Label {
                            x: 6
                            y: 4
                            width: parent.width - 12
                            height: 20
                            elide: Text.ElideRight
                            text: modelData.name
                            color: index === root.activeLayoutIndex() ? "white" : "#d6d6d6"
                            font.pixelSize: 11
                        }

                        Repeater {
                            model: modelData.zones
                            delegate: Rectangle {
                                x: modelData.x * parent.width + 3
                                y: 26 + modelData.y * 54
                                width: Math.max(3, modelData.width * parent.width - 6)
                                height: Math.max(3, modelData.height * 54 - 3)
                                radius: 2
                                color: Qt.rgba(settings.highlight_color.red, settings.highlight_color.green, settings.highlight_color.blue, index === highlightedZone && layoutDelegate.layoutIndex === root.activeLayoutIndex() ? 0.70 : 0.28)
                                border.color: Qt.rgba(1, 1, 1, 0.38)
                            }
                        }
                    }
                }
            }
        }
    }

    ShortcutHandler {
        name: "FanzyZones: Process pending action"
        text: "FanzyZones: Process pending action"
        sequence: "Meta+Ctrl+Alt+Shift+F12"
        onActivated: root.processPendingAction()
    }

    // Keyless action handlers. The real key bindings live in the daemon's
    // "fanzyzones" KGlobalAccel component; on a press the daemon invokes the
    // matching handler here by name, so the action runs with full script state
    // (current layout, window zones, overlay flash).
    ShortcutHandler {
        name: "FanzyZones: Snap window to next zone"
        text: "FanzyZones: Snap window to next zone"
        sequence: "Ctrl+Alt+Right"
        onActivated: settings.nested_enabled ? root.workspaceAction("right") : root.cycleActiveWindow(1)
    }

    ShortcutHandler {
        name: "FanzyZones: Snap window to previous zone"
        text: "FanzyZones: Snap window to previous zone"
        sequence: "Ctrl+Alt+Left"
        onActivated: settings.nested_enabled ? root.workspaceAction("left") : root.cycleActiveWindow(-1)
    }

    ShortcutHandler {
        name: "FanzyZones: Next layout"
        text: "FanzyZones: Next layout"
        sequence: "Meta+Shift+PgDown"
        onActivated: root.cycleLayout(1)
    }

    ShortcutHandler {
        name: "FanzyZones: Previous layout"
        text: "FanzyZones: Previous layout"
        sequence: "Meta+Shift+PgUp"
        onActivated: root.cycleLayout(-1)
    }

    ShortcutHandler {
        name: "FanzyZones: Snap focused window"
        text: "FanzyZones: Snap focused window"
        sequence: "Meta+Shift+Space"
        onActivated: root.snapClientToClosestZone(root.targetWindow())
    }

    ShortcutHandler {
        name: "FanzyZones: Snap all windows"
        text: "FanzyZones: Snap all windows"
        sequence: "Meta+Space"
        onActivated: root.snapAllWindows()
    }

    ShortcutHandler {
        name: "FanzyZones: Toggle zone overlay"
        text: "FanzyZones: Toggle zone overlay"
        sequence: "Ctrl+Alt+C"
        onActivated: {
            if (root.moving)
                root.overlayForced = !root.overlayForced;
        }
    }

    Repeater {
        model: [1, 2, 3, 4, 5, 6, 7, 8, 9]
        delegate: Item {
            ShortcutHandler {
                name: "FanzyZones: Snap window to zone " + modelData
                text: "FanzyZones: Snap window to zone " + modelData
                sequence: "Meta+Ctrl+" + modelData
                onActivated: root.snapActiveWindowToZone(modelData - 1)
            }
        }
    }

    Repeater {
        model: [1, 2, 3, 4, 5, 6, 7, 8, 9]
        delegate: Item {
            ShortcutHandler {
                name: "FanzyZones: Use layout " + modelData
                text: "FanzyZones: Use layout " + modelData
                sequence: "Meta+Shift+" + modelData
                onActivated: root.switchLayout(modelData - 1)
            }
        }
    }

}
