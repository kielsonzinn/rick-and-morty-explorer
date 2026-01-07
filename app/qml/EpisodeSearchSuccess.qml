import QtQuick 2.12
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15

ColumnLayout {
    id: root
    spacing: 16
    visible: false
    anchors.fill: parent
    anchors.margins: 32

    property alias btnSuccessBack: btnSuccessBack
    property alias repeater: repeater

    Flickable {
        Layout.preferredWidth: columnLayoutRepeater.width
        Layout.fillHeight: true
        contentHeight: columnLayoutRepeater.height
        Layout.alignment: Qt.AlignHCenter
        clip: true

        ColumnLayout {
            id: columnLayoutRepeater
            spacing: 4
            Layout.alignment: Qt.AlignHCenter

            Repeater {
                id: repeater

                Text {
                    Layout.alignment: Qt.AlignHCenter
                    text: modelData
                }
            }
        }
    }

    Button {
        id: btnSuccessBack
        text: qsTr("Voltar")
        Layout.alignment: Qt.AlignHCenter
    }
}
