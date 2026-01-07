import QtQuick 2.12
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15

Item {
    id: root
    anchors.fill: parent

    property alias episodeSearchInput: episodeSearchInput
    property alias episodeSearchError: episodeSearchError
    property alias episodeSearchSuccess: episodeSearchSuccess

    enum States {
        Input,
        Loading,
        Error,
        Success
    }

    property int _state: EpisodeSearchDesign.States.Input

    EpisodeSearchInput {
        id: episodeSearchInput
    }

    EpisodeSearchLoading {
        id: episodeSearchLoading
    }

    EpisodeSearchError {
        id: episodeSearchError
    }

    EpisodeSearchSuccess {
        id: episodeSearchSuccess
    }

    states: [
        State {
            name: "Loading"
            when: root._state === EpisodeSearchDesign.States.Loading

            PropertyChanges {
                target: episodeSearchLoading
                visible: true
            }

            PropertyChanges {
                target: episodeSearchInput
                visible: false
            }
        },
        State {
            name: "Error"
            when: root._state === EpisodeSearchDesign.States.Error

            PropertyChanges {
                target: episodeSearchError
                visible: true
            }

            PropertyChanges {
                target: episodeSearchInput
                visible: false
            }
        },
        State {
            name: "Success"
            when: root._state === EpisodeSearchDesign.States.Success

            PropertyChanges {
                target: episodeSearchSuccess
                visible: true
            }

            PropertyChanges {
                target: episodeSearchInput
                visible: false
            }
        }
    ]
}
