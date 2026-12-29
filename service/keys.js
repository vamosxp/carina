/*
 * A key filter for the TV's compositor, which runs this itself: first in the
 * configd list com.webos.surfacemanager.keyFilters, it sees every key before
 * LG's own. Two are taken: Source and Settings. If ours does not open, LG's does.
 */
var carinaHeld = {};

function init() {}

// lgs: the app of LG's that the key opens otherwise.
function carinaOpen(what, lgs) {
    lunaCall.send("com.webos.applicationManager", "/launch", JSON.stringify({ "id": "@OVERLAY@", "params": { "show": what } }), function (reply) {
        var ok = false;
        try { ok = JSON.parse(reply).returnValue; } catch (e) {}
        if (!ok) lunaCall.send("com.webos.service.systemUIManager", "/launch", JSON.stringify({ "appId": lgs }));
    });
}

function handleCarinaKeys(key, pressed, autoRepeat) {
    var what = key === WebOS.Key_webOS_InputSource ? "sources" : key === WebOS.Key_webOS_Settings ? "settings" : "";
    if (!what) return KeyPolicy.NextPolicy;
    if (!pressed) {
        var taken = carinaHeld[what];
        carinaHeld[what] = false;
        return taken ? KeyPolicy.Accepted : KeyPolicy.NextPolicy;
    }
    carinaHeld[what] = true;
    if (!autoRepeat) carinaOpen(what, what === "sources" ? "com.webos.app.quickinputpicker" : "com.palm.app.settings");
    return KeyPolicy.Accepted;
}
