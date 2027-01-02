import QtQuick
import QtQuick.Controls.Basic
import Arcaneum.Renderer

Window {
    id: root

    required property StartModel startModel

    function createArcanum() {
        startModel.createArcanum(nameField.text, startModel.proposeFolder(nameField.text));
    }

    width: 1280
    height: 800
    visible: true
    title: "Arcaneum"
    color: "#16181b"

    SkyItem {
        id: sky

        anchors.fill: parent
        anchors.bottomMargin: 140
    }

    Text {
        anchors.top: sky.bottom
        anchors.horizontalCenter: parent.horizontalCenter
        width: parent.width - 80
        visible: text !== ""
        text: root.startModel.arcanumName
        textFormat: Text.PlainText
        horizontalAlignment: Text.AlignHCenter
        elide: Text.ElideRight
        color: "#e8e6e1"
        font.pixelSize: 32
    }

    Item {
        anchors.top: sky.bottom
        anchors.horizontalCenter: parent.horizontalCenter
        width: 480
        height: 40
        visible: root.startModel.arcanumName === ""
        enabled: !root.startModel.busy

        TextField {
            id: nameField

            anchors.left: parent.left
            anchors.right: createButton.left
            anchors.rightMargin: 12
            height: parent.height
            focus: true
            placeholderText: "Name of the arcanum"
            Accessible.name: placeholderText
            onAccepted: root.createArcanum()
        }

        Button {
            id: createButton

            anchors.right: parent.right
            height: parent.height
            text: "Create arcanum"
            onClicked: root.createArcanum()
        }

        Text {
            anchors.top: nameField.bottom
            anchors.topMargin: 12
            anchors.horizontalCenter: parent.horizontalCenter
            width: root.width - 80
            text: root.startModel.errorMessage
            textFormat: Text.PlainText
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            color: "#e8a0a0"
            font.pixelSize: 16
        }
    }
}
