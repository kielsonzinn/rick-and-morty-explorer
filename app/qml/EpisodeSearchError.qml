import QtQuick 2.12
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

ColumnLayout {
    id: rood
    visible: false
    spacing: 16
    anchors.centerIn: parent

    property alias txtError: txtError
    property alias btnErrorBack: btnErrorBack

    Text {
        id: txtError
        color: "red"
    }

    Button {
        id: btnErrorBack
        text: qsTr("Voltar")
        Layout.alignment: Qt.AlignHCenter
    }
}
