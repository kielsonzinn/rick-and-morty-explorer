import QtQuick 2.15

import PesquisarEpisodioControl 1.0

PesquisarEpisodioDesign {
    id: root

    btnConfirm {
        onClicked: {
            //TODO DESABILITAR CAMPOS E APRESENTAR UM LOADING
            control.doSearch(tfdNumeroEpisodio.text);
        }
    }

    PesquisarEpisodioControl {
        id: control

        onMessageFail: function( message) {
            //TODO APRESENTAR MENSAGEM
        }

        onCharactersData: function(characters){
            console.log("characters", characters);
        }
    }
}
