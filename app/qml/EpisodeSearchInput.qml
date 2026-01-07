import QtQuick 2.12
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15

ColumnLayout {
    id: root
    spacing: 16
    anchors.centerIn: parent

    property alias tflEpisode: tflEpisode
    property alias btnConfirm: btnConfirm

    ColumnLayout {
        spacing: 4

        Text {
            text: qsTr("Informe o ID do episodio")
        }

        TextField {
            id: tflEpisode
            focus: true

            validator: IntValidator {
                bottom: 1
                top: 999999
            }

            inputMethodHints: Qt.ImhDigitsOnly
        }
    }

    Button {
        id: btnConfirm
        text: qsTr("Pesquisar")
        Layout.fillWidth: true
    }
}
