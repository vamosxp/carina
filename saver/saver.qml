// The screen saver: pictures that fade one into the next, or Home's sky.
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
    property bool wide: /*WIDE*/false   // the galaxy, not pictures
    property int at: Math.floor(Math.random() * pictures.length)
    property bool second: false

    function next() {
        if (pictures.length < 2) return;
        at = (at + 1 + Math.floor(Math.random() * (pictures.length - 1))) % pictures.length;
        (second ? one : two).source = pictures[at];
    }
    function ready(which) { if (which === (second ? one : two)) { second = !second; } }

    Component.onCompleted: { start(); if (wide) { sky.source = pictures[0]; } else { one.source = pictures[at]; } }
    Timer { interval: win.seconds * 1000; repeat: true; running: !win.wide && win.visible; onTriggered: win.next() }

    // Home's own galaxy (app/home.c), dimmed as it is there. Home leaves word of where in its turn it is, and
    // since when nobody has been there, so that this takes over from it. The stars are not Home's own ones.
    property real begun: 0
    property real gone: 0
    property real from: 0
    property real since: 0
    property real turn: (from + (begun + gone) / 480 % 1 + 1) % 1
    property real light: .6 - .25 * Math.max(0, Math.min(1, (begun + gone - since) / 600))
    NumberAnimation on gone { running: win.wide; from: 0; to: 864000; duration: 864000000 }
    function start() {
        var x = new XMLHttpRequest();
        begun = since = Date.now() / 1000;
        x.onreadystatechange = function () {
            var p = x.readyState === XMLHttpRequest.DONE ? String(x.responseText).split(" ") : [];
            if (p.length < 2 || isNaN(p[0]) || isNaN(p[1])) return;
            from = Number(p[0]); if (begun - p[1] < 3600) since = Number(p[1]);
        };
        x.open("GET", "file:///tmp/carina.turn"); x.send();
    }

    Image { id: sky; visible: false }
    // The clouds at half size, which is all they need and what a CX (webOS 5.6) can draw.
    ShaderEffect {
        id: clouds
        width: 960; height: 540
        visible: win.wide && sky.status === Image.Ready
        property variant source: sky
        property real turn: win.turn
        fragmentShader: "precision highp float; varying highp vec2 qt_TexCoord0; uniform sampler2D source; uniform float turn;
            vec3 at(float f, float v) { vec3 c = texture2D(source, vec2(fract(f * .1591549 + turn), .5 + v * .00125)).rgb; return c * c * 3.; }
            void main() {
                vec2 d = qt_TexCoord0 * vec2(1920., 1080.) - vec2(1293., 423.);
                float u = d.x * .83867 - d.y * .54464, v = d.x * .54464 + d.y * .83867;
                float s = clamp(u / 1120., -1., 1.), z = sqrt(1. - s * s), f = atan(s, z), w = 1. / (.36 + .64 * z), g = exp(-u * u / 176400.);
                vec3 n = at(f, (v - 16. * z) * w), b = at(3.1415927 - f, (v + 16. * z) * w * 1.087);
                vec3 c = (n * .78 + b * .42 * clamp(n.g * 3., .25, 1.)) * ((.24 + 1.05 * g) * z * z) * mix(vec3(.52, .80, 1.32), vec3(1.10, .90, .98), clamp((u + 830.) / 1390., 0., 1.));
                c += exp(-v * v / 90000.) * z * vec3(.010, .013, .030) + vec3(.0045, .007, .019);
                gl_FragColor = vec4(pow(1. - exp(-2. * c), vec3(.725)), 1.);
            }"
    }
    ShaderEffectSource { id: half; sourceItem: clouds; hideSource: true; smooth: true; visible: false; width: 960; height: 540 }
    ShaderEffect {
        anchors.fill: parent
        visible: clouds.visible
        blending: false
        property variant source: half
        property real light: win.light
        fragmentShader: "precision highp float; varying highp vec2 qt_TexCoord0; uniform sampler2D source; uniform float light;
            void main() {
                vec2 u = qt_TexCoord0;
                float far = pow((1. - .50 * pow(clamp(1. - u.x / .44, 0., 1.), .8)) * (1. - .72 * pow(clamp((u.y - .52) / .46, 0., 1.), 1.1)), .725);
                vec3 m = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(.06711056, .00583715)) + vec3(0., .37, .71))) - .5;
                gl_FragColor = vec4(texture2D(source, u).rgb * far * light + m * .0055, 1.);
            }"
    }
    // The stars, as Home has them: four columns of the mesh to a star, the outer two without height, so that nothing is drawn from one star to the next.
    ShaderEffect {
        anchors.fill: parent
        visible: clouds.visible
        mesh: GridMesh { resolution: Qt.size(4 * 2600 - 1, 1) }
        property real turn: win.turn
        property real now: win.gone % 3600
        property real light: win.light
        vertexShader: "uniform highp mat4 qt_Matrix; attribute highp vec4 qt_Vertex; attribute highp vec2 qt_MultiTexCoord0; uniform highp float turn, now, light;
            varying highp vec2 at; varying highp vec3 lit;
            highp float some(highp float p) { p = fract(p * .1031); p *= p + 33.33; p *= p + p; return fract(p); }
            void main() {
                highp float col = floor(qt_MultiTexCoord0.x * 10399. + .5), i = floor(col / 4. + .01), c = col - 4. * i;
                at = vec2(c < 1.5 ? -1. : 1., c < .5 || c > 2.5 ? 0. : qt_MultiTexCoord0.y * 2. - 1.);
                highp float h = some(i + .5), b = .10 + .90 * h * h * h * h, r = .25 + .75 * sqrt(some(i + 3000.5)), w = some(i + 6000.5);
                highp float f = (some(i + 9000.5) + turn) * 6.2831853, z = cos(f) * r, k = 1. / (1.25 - .32 * z), u = sin(f) * r * 1750. * k, v = (some(i + 12000.5) * 2. - 1.) * 1700. * k;
                highp vec2 q = vec2(1293. + u * .83867 + v * .54464, 423. - u * .54464 + v * .83867), n = q / vec2(1920., 1080.);
                gl_Position = qt_Matrix * vec4(q + at * (1.6 + 4.2 * b) * k * .95, 0., 1.);
                b *= (.78 + .22 * sin(now * (1.1 + w * 2.) + w * 40.)) * (.72 + .28 * z) * light;
                b *= pow((1. - .50 * pow(clamp(1. - n.x / .44, 0., 1.), .8)) * (1. - .72 * pow(clamp((n.y - .52) / .46, 0., 1.), 1.1)), .725);
                lit = mix(vec3(.70, .83, 1.), vec3(1., .88, .72), w * w) * b;
            }"
        fragmentShader: "varying highp vec2 at; varying highp vec3 lit;
            void main() { highp float d = dot(at, at); gl_FragColor = vec4(lit * (exp(-d * 7.) + .12 * max(0., 1. - d)), 0.); }"
    }
    Picture { id: one; opacity: win.second ? 0 : 1; onLoaded: win.ready(one) }
    Picture { id: two; opacity: win.second ? 1 : 0; onLoaded: win.ready(two) }
}
