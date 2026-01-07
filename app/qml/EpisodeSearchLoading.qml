import QtQuick 2.12
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

ColumnLayout {
    id: root
    spacing: 4
    anchors.centerIn: parent
    visible: false

    Text {
        text: qsTr("Aguarde...")
        Layout.alignment: Qt.AlignHCenter
    }

    ProgressBar {
        Layout.fillWidth: true
        indeterminate: true
    }
}
