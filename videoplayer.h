#ifndef VIDEOPLAYER_H
#define VIDEOPLAYER_H

#include <QMainWindow>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QVideoWidget>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QListWidget>
#include <QSettings>

class VideoPlayer : public QMainWindow
{
    Q_OBJECT

public:
    VideoPlayer(QWidget *parent = nullptr);
    ~VideoPlayer();

private:
    void createUI();

private slots:
    void openFile();
    void togglePlayPause();
    void stop();
    void mediaStateChanged(QMediaPlayer::PlaybackState state);
    void positionChanged(qint64 position);
    void durationChanged(qint64 duration);
    void setPosition(int position);
    void setVolume(int volume);
    void handleError(QMediaPlayer::Error error, const QString &errorString);
    void updateTimeLabel();
    void addBookmark();
    void loadVideoFolder();
    void playSelectedVideo(QListWidgetItem *item);
    void savePosition();
    void loadLastPosition();
    void bookmarkClicked(QListWidgetItem *item);

private:
    QMediaPlayer *player;
    QAudioOutput *audioOutput;
    QVideoWidget *videoWidget;
    QPushButton *playPauseButton;
    QPushButton *stopButton;
    QSlider *positionSlider;
    QSlider *volumeSlider;
    QLabel *timeLabel;
    QListWidget *bookmarksList;
    QListWidget *videoList;
    QSettings *settings;
    QList<QPair<qint64, QString>> bookmarks;  // позиция в миллисекундах → текст заметки


};

#endif // VIDEOPLAYER_H
