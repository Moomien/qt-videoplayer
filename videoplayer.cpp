#include "videoplayer.h"

#include <QFileDialog>
#include <QDir>
#include <QTime>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStyle>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QDebug>
#include <QInputDialog>


VideoPlayer::VideoPlayer(QWidget *parent)
    : QMainWindow(parent),
    player(new QMediaPlayer(this)),
    audioOutput(new QAudioOutput(this)),
    videoWidget(new QVideoWidget(this)),
    playPauseButton(new QPushButton(this)),
    stopButton(new QPushButton(this)),
    positionSlider(new QSlider(Qt::Horizontal, this)),
    volumeSlider(new QSlider(Qt::Horizontal, this)),
    timeLabel(new QLabel("00:00 / 00:00", this)),
    bookmarksList(new QListWidget(this)),
    videoList(new QListWidget(this)),
    settings(new QSettings("MyCompany", "VideoPlayer", this))
{
    player->setAudioOutput(audioOutput);
    player->setVideoOutput(videoWidget);

    createUI();

    connect(player, &QMediaPlayer::playbackStateChanged, this, &VideoPlayer::mediaStateChanged);
    connect(player, &QMediaPlayer::positionChanged, this, &VideoPlayer::positionChanged);
    connect(player, &QMediaPlayer::durationChanged, this, &VideoPlayer::durationChanged);
    connect(player, &QMediaPlayer::errorOccurred, this, &VideoPlayer::handleError);

    connect(positionSlider, &QSlider::sliderMoved, this, &VideoPlayer::setPosition);
    connect(volumeSlider, &QSlider::sliderMoved, this, &VideoPlayer::setVolume);
    connect(bookmarksList, &QListWidget::itemDoubleClicked, this, &VideoPlayer::playSelectedVideo);
    connect(videoList, &QListWidget::itemDoubleClicked, this, &VideoPlayer::playSelectedVideo);

    volumeSlider->setValue(50);
    audioOutput->setVolume(0.5);

    loadLastPosition();
}

VideoPlayer::~VideoPlayer()
{
    savePosition();
}

void VideoPlayer::createUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QPushButton *openButton = new QPushButton("Open", this);
    QPushButton *bookmarkButton = new QPushButton("Add Bookmark", this);
    QPushButton *folderButton = new QPushButton("Open Folder", this);

    playPauseButton->setText("Play");
    stopButton->setText("Stop");

    QHBoxLayout *controlLayout = new QHBoxLayout;
    controlLayout->addWidget(openButton);
    controlLayout->addWidget(playPauseButton);
    controlLayout->addWidget(stopButton);
    controlLayout->addWidget(positionSlider);
    controlLayout->addWidget(timeLabel);

    QHBoxLayout *volumeLayout = new QHBoxLayout;
    volumeLayout->addWidget(new QLabel("Volume", this));
    volumeLayout->addWidget(volumeSlider);

    QVBoxLayout *leftLayout = new QVBoxLayout;
    leftLayout->addWidget(videoWidget);
    leftLayout->addLayout(controlLayout);
    leftLayout->addLayout(volumeLayout);
    leftLayout->addWidget(bookmarkButton);

    QVBoxLayout *rightLayout = new QVBoxLayout;
    rightLayout->addWidget(folderButton);
    rightLayout->addWidget(videoList);
    rightLayout->addWidget(new QLabel("Bookmarks", this));
    rightLayout->addWidget(bookmarksList);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->addLayout(leftLayout, 3);
    mainLayout->addLayout(rightLayout, 1);

    connect(openButton, &QPushButton::clicked, this, &VideoPlayer::openFile);
    connect(playPauseButton, &QPushButton::clicked, this, &VideoPlayer::togglePlayPause);
    connect(stopButton, &QPushButton::clicked, this, &VideoPlayer::stop);
    connect(bookmarkButton, &QPushButton::clicked, this, &VideoPlayer::addBookmark);
    connect(folderButton, &QPushButton::clicked, this, &VideoPlayer::loadVideoFolder);
    connect(bookmarksList, &QListWidget::itemClicked, this, &VideoPlayer::bookmarkClicked);

}

void VideoPlayer::openFile()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Open Video File", "", "Video Files (*.mp4 *.avi *.mkv)");
    if (!fileName.isEmpty()) {
        player->setSource(QUrl::fromLocalFile(fileName));
        player->play();
    }
}

void VideoPlayer::togglePlayPause()
{
    if (player->playbackState() == QMediaPlayer::PlayingState) {
        player->pause();
    } else {
        player->play();
    }
}

void VideoPlayer::stop()
{
    player->stop();
}

void VideoPlayer::mediaStateChanged(QMediaPlayer::PlaybackState state)
{
    if (state == QMediaPlayer::PlayingState) {
        playPauseButton->setText("Pause");
    } else {
        playPauseButton->setText("Play");
    }
}

void VideoPlayer::positionChanged(qint64 position)
{
    positionSlider->setValue(static_cast<int>(position));
    updateTimeLabel();
}

void VideoPlayer::durationChanged(qint64 duration)
{
    positionSlider->setRange(0, static_cast<int>(duration));
    updateTimeLabel();
}

void VideoPlayer::setPosition(int position)
{
    player->setPosition(position);
}

void VideoPlayer::setVolume(int volume)
{
    audioOutput->setVolume(volume / 100.0);
}

void VideoPlayer::handleError(QMediaPlayer::Error error, const QString &errorString)
{
    Q_UNUSED(error)
    QMessageBox::critical(this, "Error", errorString);
}

void VideoPlayer::updateTimeLabel()
{
    QTime currentTime(0, 0);
    currentTime = currentTime.addMSecs(player->position());

    QTime totalTime(0, 0);
    totalTime = totalTime.addMSecs(player->duration());

    timeLabel->setText(currentTime.toString("mm:ss") + " / " + totalTime.toString("mm:ss"));
}

// void VideoPlayer::addBookmark()
// {
//     QTime bookmarkTime(0, 0);
//     bookmarkTime = bookmarkTime.addMSecs(player->position());
//     bookmarksList->addItem(bookmarkTime.toString("mm:ss"));
// }

void VideoPlayer::addBookmark()
{
    qint64 position = player->position();
    QTime bookmarkTime(0, 0);
    bookmarkTime = bookmarkTime.addMSecs(static_cast<int>(position));

    bool ok;
    QString text = QInputDialog::getText(this, "Add Bookmark", "Enter bookmark description:", QLineEdit::Normal, "", &ok);
    if (ok && !text.isEmpty()) {
        QString bookmark = bookmarkTime.toString("mm:ss") + " - " + text;
        bookmarksList->addItem(bookmark);
        bookmarks.append({position, text});
    }
}

void VideoPlayer::bookmarkClicked(QListWidgetItem *item)
{
    int index = bookmarksList->row(item);
    if (index >= 0 && index < bookmarks.size()) {
        qint64 position = bookmarks[index].first;
        player->setPosition(position);
    }
}

void VideoPlayer::loadVideoFolder()
{
    QString dir = QFileDialog::getExistingDirectory(this, "Open Video Folder");
    if (!dir.isEmpty()) {
        QDir directory(dir);
        QStringList videos = directory.entryList(QStringList() << "*.mp4" << "*.avi" << "*.mkv", QDir::Files);
        for (const QString &video : videos) {
            QListWidgetItem *item = new QListWidgetItem(video);
            item->setData(Qt::UserRole, dir + "/" + video);
            videoList->addItem(item);
        }
    }
}

void VideoPlayer::playSelectedVideo(QListWidgetItem *item)
{
    QString filePath = item->data(Qt::UserRole).toString();
    if (!filePath.isEmpty()) {
        player->setSource(QUrl::fromLocalFile(filePath));
        player->play();
    }
}

void VideoPlayer::savePosition()
{
    if (player->source().isLocalFile()) {
        settings->setValue(player->source().toLocalFile(), player->position());
    }
}

void VideoPlayer::loadLastPosition()
{
    QString lastFile = settings->value("lastFile").toString();
    if (!lastFile.isEmpty() && QFile::exists(lastFile)) {
        qint64 lastPos = settings->value(lastFile).toLongLong();
        player->setSource(QUrl::fromLocalFile(lastFile));
        player->setPosition(lastPos);
    }
}
