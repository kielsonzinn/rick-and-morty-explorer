import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    anchors.fill: parent

    property alias btnConfirm: btnConfirm
    property alias tfdNumeroEpisodio: tfdNumeroEpisodio


    ColumnLayout {
        spacing: 8
        anchors.centerIn: parent

        Text {
            id: dsLabel
            text: "Informe o numero do episodio"
            Layout.alignment: Qt.AlignHCenter
        }

        TextField {
            id: tfdNumeroEpisodio
            //TODO PERMITIR APENAS NUMEROS
        }

        Button {
            id: btnConfirm
            Layout.alignment: Qt.AlignHCenter

            text: "Pesquisar"
        }
    }

}
