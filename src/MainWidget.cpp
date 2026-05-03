#if _MSC_VER
#pragma execution_character_set("utf-8")
#endif

#include "MainWidget.h"
#include <QFont>
#include <QPalette>
#include <QColor>
#include <QSpacerItem>
#include <QMessageBox>

MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
    , m_pet(nullptr)
    , m_messageTimer(new QTimer(this))
    , m_moodTimer(new QTimer(this))
    , m_isAnimating(false)
{
    setupUI();
    setupConnections();

    m_messageTimer->setSingleShot(true);
    connect(m_messageTimer, &QTimer::timeout, this, &MainWidget::clearMessage);

    connect(m_moodTimer, &QTimer::timeout, this, &MainWidget::updatePetMood);
    m_moodTimer->start(2000);
}

MainWidget::~MainWidget()
{
    m_messageTimer->stop();
    m_moodTimer->stop();
}

void MainWidget::setPet(Pet *pet)
{
    if (m_pet) {
        disconnect(m_pet, &Pet::statusChanged, this, &MainWidget::updateDisplay);
        disconnect(m_pet, &Pet::message, this, &MainWidget::onMessage);
        disconnect(m_pet, &Pet::levelUp, this, &MainWidget::onLevelUp);
    }

    m_pet = pet;

    if (m_pet) {
        connect(m_pet, &Pet::statusChanged, this, &MainWidget::updateDisplay);
        connect(m_pet, &Pet::message, this, &MainWidget::onMessage);
        connect(m_pet, &Pet::levelUp, this, &MainWidget::onLevelUp);
        updateDisplay();
    }
}

void MainWidget::updateDisplay()
{
    if (!m_pet)
        return;

    m_petEmojiLabel->setText(m_pet->getEmoji());
    m_petNameLabel->setText(m_pet->getName());
    m_levelLabel->setText(QStringLiteral("等级 %1").arg(m_pet->getLevel()));
    m_moodLabel->setText(getMoodEmoji());

    int hunger = m_pet->getHunger();
    int cleanliness = m_pet->getCleanliness();
    int happiness = m_pet->getHappiness();
    int energy = m_pet->getEnergy();

    m_hungerBar->setValue(hunger);
    m_cleanlinessBar->setValue(cleanliness);
    m_happinessBar->setValue(happiness);
    m_energyBar->setValue(energy);

    m_hungerBar->setStyleSheet(QStringLiteral("QProgressBar { border: 2px solid #FFB6C1; border-radius: 10px; background-color: white; text-align: center; font-weight: bold; } QProgressBar::chunk { background-color: %1; border-radius: 8px; }").arg(getStatusColor(hunger)));
    m_cleanlinessBar->setStyleSheet(QStringLiteral("QProgressBar { border: 2px solid #FFB6C1; border-radius: 10px; background-color: white; text-align: center; font-weight: bold; } QProgressBar::chunk { background-color: %1; border-radius: 8px; }").arg(getStatusColor(cleanliness)));
    m_happinessBar->setStyleSheet(QStringLiteral("QProgressBar { border: 2px solid #FFB6C1; border-radius: 10px; background-color: white; text-align: center; font-weight: bold; } QProgressBar::chunk { background-color: %1; border-radius: 8px; }").arg(getStatusColor(happiness)));
    m_energyBar->setStyleSheet(QStringLiteral("QProgressBar { border: 2px solid #FFB6C1; border-radius: 10px; background-color: white; text-align: center; font-weight: bold; } QProgressBar::chunk { background-color: %1; border-radius: 8px; }").arg(getStatusColor(energy)));

    m_hungerLabel->setText(QStringLiteral("🍖 饥饿值：%1%").arg(hunger));
    m_cleanlinessLabel->setText(QStringLiteral("🛁 清洁值：%1%").arg(cleanliness));
    m_happinessLabel->setText(QStringLiteral("😊 快乐值：%1%").arg(happiness));
    m_energyLabel->setText(QStringLiteral("⚡ 体力值：%1%").arg(energy));
}

void MainWidget::onFeedClicked()
{
    if (m_pet) {
        m_pet->feed();
    }
}

void MainWidget::onBathClicked()
{
    if (m_pet) {
        m_pet->bath();
    }
}

void MainWidget::onPlayClicked()
{
    if (m_pet) {
        m_pet->play();
    }
}

void MainWidget::onSleepClicked()
{
    if (m_pet) {
        m_pet->sleep();
    }
}

void MainWidget::onMessage(const QString &msg)
{
    m_messageLabel->setText(msg);
    m_messageLabel->setStyleSheet(QStringLiteral("QLabel { color: #FF69B4; background-color: rgba(255, 255, 255, 200); border-radius: 10px; padding: 10px; }"));
    m_messageLabel->setVisible(true);
    m_messageTimer->start(3000);
}

void MainWidget::onLevelUp(int level)
{
    QMessageBox::information(this, QStringLiteral("恭喜！"), QStringLiteral("🎉 恭喜您的宠物升级到 %1 级！").arg(level));
}

void MainWidget::clearMessage()
{
    m_messageLabel->setVisible(false);
}

void MainWidget::updatePetMood()
{
    if (!m_pet)
        return;

    if (!m_isAnimating) {
        m_isAnimating = true;
        m_petEmojiLabel->setStyleSheet(QStringLiteral("QLabel { font-size: 96px; color: #FF69B4; }"));
        QTimer::singleShot(200, [=]() {
            m_petEmojiLabel->setStyleSheet(QStringLiteral("QLabel { font-size: 80px; color: #FF69B4; }"));
            m_isAnimating = false;
        });
    }
}

void MainWidget::setupUI()
{
    setMinimumSize(600, 700);

    QPalette pal = palette();
    pal.setColor(QPalette::Window, QColor(255, 240, 245));
    setPalette(pal);
    setAutoFillBackground(true);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    QWidget *petInfoWidget = new QWidget();
    petInfoWidget->setStyleSheet(QStringLiteral("QWidget { background-color: rgba(255, 255, 255, 200); border-radius: 15px; }"));
    QVBoxLayout *petInfoLayout = new QVBoxLayout(petInfoWidget);
    petInfoLayout->setSpacing(10);

    m_petEmojiLabel = new QLabel(QStringLiteral("🐱"));
    QFont emojiFont(QStringLiteral("Segoe UI Emoji"), 80);
    m_petEmojiLabel->setFont(emojiFont);
    m_petEmojiLabel->setAlignment(Qt::AlignCenter);
    m_petEmojiLabel->setStyleSheet(QStringLiteral("QLabel { color: #FF69B4; }"));
    petInfoLayout->addWidget(m_petEmojiLabel);

    QHBoxLayout *nameLevelLayout = new QHBoxLayout();
    nameLevelLayout->setSpacing(20);

    m_petNameLabel = new QLabel(QStringLiteral("我的宠物"));
    QFont nameFont(QStringLiteral("微软雅黑"), 20, QFont::Bold);
    m_petNameLabel->setFont(nameFont);
    m_petNameLabel->setStyleSheet(QStringLiteral("color: #FF69B4;"));
    m_petNameLabel->setAlignment(Qt::AlignCenter);
    nameLevelLayout->addWidget(m_petNameLabel);

    m_levelLabel = new QLabel(QStringLiteral("等级 1"));
    QFont levelFont(QStringLiteral("微软雅黑"), 16, QFont::Bold);
    m_levelLabel->setFont(levelFont);
    m_levelLabel->setStyleSheet(QStringLiteral("color: #FFD700;"));
    m_levelLabel->setAlignment(Qt::AlignCenter);
    nameLevelLayout->addWidget(m_levelLabel);

    nameLevelLayout->addStretch();

    m_moodLabel = new QLabel(QStringLiteral("😊"));
    QFont moodFont(QStringLiteral("Segoe UI Emoji"), 32);
    m_moodLabel->setFont(moodFont);
    m_moodLabel->setAlignment(Qt::AlignCenter);
    nameLevelLayout->addWidget(m_moodLabel);

    petInfoLayout->addLayout(nameLevelLayout);

    mainLayout->addWidget(petInfoWidget);

    m_messageLabel = new QLabel(QStringLiteral(""));
    QFont msgFont(QStringLiteral("微软雅黑"), 14);
    m_messageLabel->setFont(msgFont);
    m_messageLabel->setAlignment(Qt::AlignCenter);
    m_messageLabel->setWordWrap(true);
    m_messageLabel->setVisible(false);
    m_messageLabel->setMinimumHeight(50);
    mainLayout->addWidget(m_messageLabel);

    QGroupBox *statusGroup = new QGroupBox(QStringLiteral("宠物状态"));
    QFont groupFont(QStringLiteral("微软雅黑"), 14, QFont::Bold);
    statusGroup->setFont(groupFont);
    statusGroup->setStyleSheet(QStringLiteral("QGroupBox { border: 2px solid #FFB6C1; border-radius: 10px; margin-top: 10px; padding: 15px; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; color: #FF69B4; }"));

    QGridLayout *statusLayout = new QGridLayout(statusGroup);
    statusLayout->setSpacing(15);
    statusLayout->setContentsMargins(20, 20, 20, 20);

    QFont labelFont(QStringLiteral("微软雅黑"), 12);

    m_hungerLabel = new QLabel(QStringLiteral("🍖 饥饿值：80%"));
    m_hungerLabel->setFont(labelFont);
    m_hungerLabel->setStyleSheet(QStringLiteral("color: #666;"));
    statusLayout->addWidget(m_hungerLabel, 0, 0);

    m_hungerBar = new QProgressBar();
    m_hungerBar->setRange(0, 100);
    m_hungerBar->setValue(80);
    m_hungerBar->setMinimumHeight(25);
    m_hungerBar->setStyleSheet(QStringLiteral("QProgressBar { border: 2px solid #FFB6C1; border-radius: 10px; background-color: white; text-align: center; font-weight: bold; } QProgressBar::chunk { background-color: #90EE90; border-radius: 8px; }"));
    statusLayout->addWidget(m_hungerBar, 0, 1);

    m_cleanlinessLabel = new QLabel(QStringLiteral("🛁 清洁值：80%"));
    m_cleanlinessLabel->setFont(labelFont);
    m_cleanlinessLabel->setStyleSheet(QStringLiteral("color: #666;"));
    statusLayout->addWidget(m_cleanlinessLabel, 1, 0);

    m_cleanlinessBar = new QProgressBar();
    m_cleanlinessBar->setRange(0, 100);
    m_cleanlinessBar->setValue(80);
    m_cleanlinessBar->setMinimumHeight(25);
    m_cleanlinessBar->setStyleSheet(QStringLiteral("QProgressBar { border: 2px solid #FFB6C1; border-radius: 10px; background-color: white; text-align: center; font-weight: bold; } QProgressBar::chunk { background-color: #90EE90; border-radius: 8px; }"));
    statusLayout->addWidget(m_cleanlinessBar, 1, 1);

    m_happinessLabel = new QLabel(QStringLiteral("😊 快乐值：80%"));
    m_happinessLabel->setFont(labelFont);
    m_happinessLabel->setStyleSheet(QStringLiteral("color: #666;"));
    statusLayout->addWidget(m_happinessLabel, 2, 0);

    m_happinessBar = new QProgressBar();
    m_happinessBar->setRange(0, 100);
    m_happinessBar->setValue(80);
    m_happinessBar->setMinimumHeight(25);
    m_happinessBar->setStyleSheet(QStringLiteral("QProgressBar { border: 2px solid #FFB6C1; border-radius: 10px; background-color: white; text-align: center; font-weight: bold; } QProgressBar::chunk { background-color: #90EE90; border-radius: 8px; }"));
    statusLayout->addWidget(m_happinessBar, 2, 1);

    m_energyLabel = new QLabel(QStringLiteral("⚡ 体力值：80%"));
    m_energyLabel->setFont(labelFont);
    m_energyLabel->setStyleSheet(QStringLiteral("color: #666;"));
    statusLayout->addWidget(m_energyLabel, 3, 0);

    m_energyBar = new QProgressBar();
    m_energyBar->setRange(0, 100);
    m_energyBar->setValue(80);
    m_energyBar->setMinimumHeight(25);
    m_energyBar->setStyleSheet(QStringLiteral("QProgressBar { border: 2px solid #FFB6C1; border-radius: 10px; background-color: white; text-align: center; font-weight: bold; } QProgressBar::chunk { background-color: #90EE90; border-radius: 8px; }"));
    statusLayout->addWidget(m_energyBar, 3, 1);

    mainLayout->addWidget(statusGroup);

    QGroupBox *actionGroup = new QGroupBox(QStringLiteral("照顾宠物"));
    actionGroup->setFont(groupFont);
    actionGroup->setStyleSheet(QStringLiteral("QGroupBox { border: 2px solid #FFB6C1; border-radius: 10px; margin-top: 10px; padding: 15px; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; color: #FF69B4; }"));

    QHBoxLayout *actionLayout = new QHBoxLayout(actionGroup);
    actionLayout->setSpacing(15);
    actionLayout->setContentsMargins(20, 20, 20, 20);

    QFont btnFont(QStringLiteral("微软雅黑"), 12, QFont::Bold);

    m_feedButton = new QPushButton(QStringLiteral("🍖 喂食"));
    m_feedButton->setFont(btnFont);
    m_feedButton->setMinimumSize(120, 50);
    m_feedButton->setStyleSheet(QStringLiteral("QPushButton { background-color: #FF9999; color: white; border-radius: 25px; border: none; } QPushButton:hover { background-color: #FF6666; } QPushButton:pressed { background-color: #FF3333; }"));
    actionLayout->addWidget(m_feedButton);

    m_bathButton = new QPushButton(QStringLiteral("🛁 洗澡"));
    m_bathButton->setFont(btnFont);
    m_bathButton->setMinimumSize(120, 50);
    m_bathButton->setStyleSheet(QStringLiteral("QPushButton { background-color: #66CCFF; color: white; border-radius: 25px; border: none; } QPushButton:hover { background-color: #3399FF; } QPushButton:pressed { background-color: #0066CC; }"));
    actionLayout->addWidget(m_bathButton);

    m_playButton = new QPushButton(QStringLiteral("🎮 玩耍"));
    m_playButton->setFont(btnFont);
    m_playButton->setMinimumSize(120, 50);
    m_playButton->setStyleSheet(QStringLiteral("QPushButton { background-color: #FFCC66; color: white; border-radius: 25px; border: none; } QPushButton:hover { background-color: #FF9933; } QPushButton:pressed { background-color: #FF6600; }"));
    actionLayout->addWidget(m_playButton);

    m_sleepButton = new QPushButton(QStringLiteral("😴 睡觉"));
    m_sleepButton->setFont(btnFont);
    m_sleepButton->setMinimumSize(120, 50);
    m_sleepButton->setStyleSheet(QStringLiteral("QPushButton { background-color: #9966CC; color: white; border-radius: 25px; border: none; } QPushButton:hover { background-color: #6633CC; } QPushButton:pressed { background-color: #330099; }"));
    actionLayout->addWidget(m_sleepButton);

    mainLayout->addWidget(actionGroup);

    mainLayout->addSpacerItem(new QSpacerItem(20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding));

    setLayout(mainLayout);
}

void MainWidget::setupConnections()
{
    connect(m_feedButton, &QPushButton::clicked, this, &MainWidget::onFeedClicked);
    connect(m_bathButton, &QPushButton::clicked, this, &MainWidget::onBathClicked);
    connect(m_playButton, &QPushButton::clicked, this, &MainWidget::onPlayClicked);
    connect(m_sleepButton, &QPushButton::clicked, this, &MainWidget::onSleepClicked);
}

QString MainWidget::getMoodEmoji() const
{
    if (!m_pet)
        return QStringLiteral("😊");

    int avg = (m_pet->getHunger() + m_pet->getCleanliness() + m_pet->getHappiness() + m_pet->getEnergy()) / 4;

    if (avg >= 80)
        return QStringLiteral("🥰");
    else if (avg >= 60)
        return QStringLiteral("😊");
    else if (avg >= 40)
        return QStringLiteral("😐");
    else if (avg >= 20)
        return QStringLiteral("😢");
    else
        return QStringLiteral("😭");
}

QString MainWidget::getStatusColor(int value) const
{
    if (value >= 70)
        return QStringLiteral("#90EE90");
    else if (value >= 40)
        return QStringLiteral("#FFD700");
    else
        return QStringLiteral("#FF6347");
}
