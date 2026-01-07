import QtQuick 2.12
import EpisodeControl 1.0

EpisodeSearchDesign {
    id: root

    episodeSearchInput {
        btnConfirm {
            onClicked: function() {
                root._state = EpisodeSearchDesign.States.Loading;
                control.doSearch(episodeSearchInput.tflEpisode.text);
            }
        }
    }

    episodeSearchError {
        btnErrorBack {
            onClicked: function() {
                _backToSearch();
            }
        }
    }

    episodeSearchSuccess {
        btnSuccessBack {
            onClicked: function() {
                _backToSearch();
            }
        }
    }

    function _backToSearch() {
        root._state = EpisodeSearchDesign.States.Input;
        episodeSearchInput.tflEpisode.forceActiveFocus();
        episodeSearchInput.tflEpisode.selectAll();
    }

    EpisodeControl {
        id: control

        onSearchFail: function(message) {
            episodeSearchError.txtError.text = message;
            root._state = EpisodeSearchDesign.States.Error;
        }

        onCharactersData: function(characters) {
            episodeSearchSuccess.repeater.model = characters;
            root._state = EpisodeSearchDesign.States.Success;
        }
    }
}
