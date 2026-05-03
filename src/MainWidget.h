#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QProgressBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QTimer>
#include "Pet.h"

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MainWidget(QWidget *parent = nullptr);
    ~MainWidget();

    void setPet(Pet *pet);
    void updateDisplay();

signals:
    void backToStart();

private slots:
    void onFeedClicked();
    void onBathClicked();
    void onPlayClicked();
    void onSleepClicked();
    void onMessage(const QString &msg);
    void onLevelUp(int level);
    void clearMessage();
    void updatePetMood();

private:
    void setupUI();
    void setupConnections();
    QString getMoodEmoji() const;
    QString getStatusColor(int value) const;

    Pet *m_pet;

    QLabel *m_petEmojiLabel;
    QLabel *m_petNameLabel;
    QLabel *m_levelLabel;
    QLabel *m_moodLabel;

    QProgressBar *m_hungerBar;
    QProgressBar *m_cleanlinessBar;
    QProgressBar *m_happinessBar;
    QProgressBar *m_energyBar;

    QLabel *m_hungerLabel;
    QLabel *m_cleanlinessLabel;
    QLabel *m_happinessLabel;
    QLabel *m_energyLabel;

    QPushButton *m_feedButton;
    QPushButton *m_bathButton;
    QPushButton *m_playButton;
    QPushButton *m_sleepButton;

    QLabel *m_messageLabel;
    QTimer *m_messageTimer;

    QTimer *m_moodTimer;
    bool m_isAnimating;
};

#endif // MAINWIDGET_H
