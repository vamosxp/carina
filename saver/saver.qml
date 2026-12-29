// The screen saver: pictures that drift and fade one into the next, so that nothing stays still on an OLED panel.
// service/saver.js writes the pictures and the seconds in.
import QtQuick 2.6
import Eos.Window 0.1

WebOSWindow {
    id: win
    width: 1920; height: 1080
    windowType: "_WEBOS_WINDOW_TYPE_SCREENSAVER"
    appId: "com.webos.app.screensaver"
    title: "Screen Saver"
    visible: true
    color: "black"

    property var pictures: /*PICTURES*/[]
    property int seconds: /*SECONDS*/30
    property bool wide: /*WIDE*/false   // one long picture that joins at its ends, not many
    property int at: Math.floor(Math.random() * pictures.length)
    property bool second: false

    function next() {
        if (pictures.length < 2) return;
        at = (at + 1 + Math.floor(Math.random() * (pictures.length - 1))) % pictures.length;
        (second ? one : two).source = pictures[at];
    }
    function ready(which) { if (which === (second ? one : two)) { second = !second; which.drift(); } }

    Component.onCompleted: { if (wide) { sky.source = pictures[0]; } else { one.source = pictures[at]; one.drift(); } }
    Timer { interval: win.seconds * 1000; repeat: true; running: !win.wide && win.visible; onTriggered: win.next() }

    // The sky is kept as the square root of a third of its light, as the app reads it.
    Image { id: sky; visible: false }
    ShaderEffect {
        anchors.fill: parent
        visible: win.wide && sky.status === Image.Ready
        property variant source: sky
        property real off: 0
        NumberAnimation on off { running: win.wide; from: 0; to: 1; duration: 1800000; loops: Animation.Infinite }
        fragmentShader: "precision highp float; varying highp vec2 qt_TexCoord0; uniform sampler2D source; uniform float off;
            void main() { vec3 c = texture2D(source, vec2(fract(off + qt_TexCoord0.x * .2315), qt_TexCoord0.y)).rgb; gl_FragColor = vec4(c * c * 3., 1.); }"
    }
    Picture { id: one; seconds: win.seconds; opacity: win.second ? 0 : 1; onLoaded: win.ready(one) }
    Picture { id: two; seconds: win.seconds; opacity: win.second ? 1 : 0; onLoaded: win.ready(two) }
}
