import QtQuick 2.6

Image {
    id: picture
    property int seconds: 30
    signal loaded()
    function drift() { grow.restart(); }

    width: 1920; height: 1080
    sourceSize.width: 1920
    fillMode: Image.PreserveAspectCrop
    asynchronous: true
    cache: false
    onStatusChanged: if (status === Image.Ready) loaded()
    Behavior on opacity { NumberAnimation { duration: 2500; easing.type: Easing.InOutQuad } }
    NumberAnimation on scale { id: grow; running: false; from: 1.0; to: 1.08; duration: picture.seconds * 1000 + 3000 }
}
