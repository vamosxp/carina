import QtQuick 2.6

Image {
    id: picture
    signal loaded()

    width: 1920; height: 1080
    sourceSize.width: 1920
    fillMode: Image.PreserveAspectFit // LG's have a frame round them, which stays whole and still
    asynchronous: true
    cache: false
    onStatusChanged: if (status === Image.Ready) loaded()
    Behavior on opacity { NumberAnimation { duration: 2500; easing.type: Easing.InOutQuad } }
}
