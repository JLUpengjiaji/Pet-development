#if _MSC_VER
#pragma execution_character_set("utf-8")
#endif

#include "StartWidget.h"
#include <QFont>
#include <QPalette>
#include <QColor>
#include <QSpacerItem>

StartWidget::StartWidget(QWidget *parent)
    : QWidget(parent)
    , m_hasSavedPet(false)
{
    setupUI();
    setupConnections();
}

StartWidget::~StartWidget()
{
}

QString StartWidget::getPetName() const
{
    return m_nameLineEdit->text().trimmed();
}

int StartWidget::getPetType() const
{
    return m_typeButtonGroup->checkedId();
}

void StartWidget::setHasSavedPet(bool hasSaved)
{
    m_hasSavedPet = hasSaved;
    m_continueButton->setEnabled(hasSaved);
    m_continueButton->setVisible(hasSaved);
}

void StartWidget::onStartClicked()
{
    emit startNewPet();
}

void StartWidget::onContinueClicked()
{
    emit continueWithPet();
}

void StartWidget::updatePreview(int type)
{
    QString emoji;
    QString desc;

    switch (type) {
    case 0:
        emoji = QStringLiteral("🐱");
        desc = QStringLiteral("可爱的小猫，喜欢睡觉和玩毛线球");
        break;
    case 1:
        emoji = QStringLiteral("🐶");
        desc = QStringLiteral("忠诚的小狗，喜欢玩耍和散步");
        break;
    case 2:
        emoji = QStringLiteral("🐰");
        desc = QStringLiteral("活泼的兔子，喜欢胡萝卜和蹦蹦跳跳");
        break;
    default:
        emoji = QStringLiteral("🐾");
        desc = QStringLiteral("可爱的宠物");
    }

    m_previewEmojiLabel->setText(emoji);
    m_previewLabel->setText(desc);
}

void StartWidget::setupUI()
{
    setMinimumSize(500, 600);

    QPalette pal = palette();
    pal.setColor(QPalette::Window, QColor(255, 240, 245));
    setPalette(pal);
    setAutoFillBackground(true);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(30, 30, 30, 30);

    m_titleLabel = new QLabel(QStringLiteral("欢迎来到云养宠物！"));
    QFont titleFont(QStringLiteral("微软雅黑"), 24, QFont::Bold);
    m_titleLabel->setFont(titleFont);
    m_titleLabel->setAlignment(Qt::AlignCenter);
    m_titleLabel->setStyleSheet(QStringLiteral("color: #FF69B4;"));
    mainLayout->addWidget(m_titleLabel);

    QHBoxLayout *previewLayout = new QHBoxLayout();
    previewLayout->setSpacing(20);

    m_previewEmojiLabel = new QLabel(QStringLiteral("🐱"));
    QFont emojiFont(QStringLiteral("Segoe UI Emoji"), 72);
    m_previewEmojiLabel->setFont(emojiFont);
    m_previewEmojiLabel->setAlignment(Qt::AlignCenter);
    m_previewEmojiLabel->setMinimumSize(150, 150);
    previewLayout->addWidget(m_previewEmojiLabel);

    m_previewLabel = new QLabel(QStringLiteral("可爱的小猫，喜欢睡觉和玩毛线球"));
    QFont descFont(QStringLiteral("微软雅黑"), 12);
    m_previewLabel->setFont(descFont);
    m_previewLabel->setWordWrap(true);
    m_previewLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_previewLabel->setStyleSheet(QStringLiteral("color: #666;"));
    previewLayout->addWidget(m_previewLabel, 1);

    mainLayout->addLayout(previewLayout);

    m_typeGroup = new QGroupBox(QStringLiteral("选择宠物类型"));
    QFont groupFont(QStringLiteral("微软雅黑"), 14, QFont::Bold);
    m_typeGroup->setFont(groupFont);
    m_typeGroup->setStyleSheet(QStringLiteral("QGroupBox { border: 2px solid #FFB6C1; border-radius: 10px; margin-top: 10px; padding: 15px; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; color: #FF69B4; }"));

    QHBoxLayout *typeLayout = new QHBoxLayout(m_typeGroup);
    typeLayout->setSpacing(20);

    m_typeButtonGroup = new QButtonGroup(this);

    QFont radioFont(QStringLiteral("微软雅黑"), 12);

    m_catRadio = new QRadioButton(QStringLiteral("🐱 小猫"));
    m_catRadio->setFont(radioFont);
    m_catRadio->setChecked(true);
    m_typeButtonGroup->addButton(m_catRadio, 0);
    typeLayout->addWidget(m_catRadio);

    m_dogRadio = new QRadioButton(QStringLiteral("🐶 小狗"));
    m_dogRadio->setFont(radioFont);
    m_typeButtonGroup->addButton(m_dogRadio, 1);
    typeLayout->addWidget(m_dogRadio);

    m_rabbitRadio = new QRadioButton(QStringLiteral("🐰 兔子"));
    m_rabbitRadio->setFont(radioFont);
    m_typeButtonGroup->addButton(m_rabbitRadio, 2);
    typeLayout->addWidget(m_rabbitRadio);

    mainLayout->addWidget(m_typeGroup);

    QHBoxLayout *nameLayout = new QHBoxLayout();
    nameLayout->setSpacing(10);

    m_nameLabel = new QLabel(QStringLiteral("宠物名字："));
    QFont nameFont(QStringLiteral("微软雅黑"), 14, QFont::Bold);
    m_nameLabel->setFont(nameFont);
    m_nameLabel->setStyleSheet(QStringLiteral("color: #FF69B4;"));
    nameLayout->addWidget(m_nameLabel);

    m_nameLineEdit = new QLineEdit();
    m_nameLineEdit->setFont(QFont(QStringLiteral("微软雅黑"), 12));
    m_nameLineEdit->setPlaceholderText(QStringLiteral("请输入宠物名字..."));
    m_nameLineEdit->setMinimumHeight(40);
    m_nameLineEdit->setStyleSheet(QStringLiteral("QLineEdit { border: 2px solid #FFB6C1; border-radius: 10px; padding: 5px 15px; background-color: white; } QLineEdit:focus { border-color: #FF69B4; }"));
    nameLayout->addWidget(m_nameLineEdit, 1);

    mainLayout->addLayout(nameLayout);

    mainLayout->addSpacerItem(new QSpacerItem(20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding));

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(20);

    m_continueButton = new QPushButton(QStringLiteral("继续游戏"));
    m_continueButton->setFont(QFont(QStringLiteral("微软雅黑"), 14, QFont::Bold));
    m_continueButton->setMinimumHeight(50);
    m_continueButton->setMinimumWidth(150);
    m_continueButton->setStyleSheet(QStringLiteral("QPushButton { background-color: #87CEEB; color: white; border-radius: 25px; border: none; } QPushButton:hover { background-color: #5DADE2; } QPushButton:disabled { background-color: #C0C0C0; }"));
    m_continueButton->setVisible(false);
    buttonLayout->addWidget(m_continueButton);

    m_startButton = new QPushButton(QStringLiteral("开始领养！"));
    m_startButton->setFont(QFont(QStringLiteral("微软雅黑"), 14, QFont::Bold));
    m_startButton->setMinimumHeight(50);
    m_startButton->setMinimumWidth(150);
    m_startButton->setStyleSheet(QStringLiteral("QPushButton { background-color: #FF69B4; color: white; border-radius: 25px; border: none; } QPushButton:hover { background-color: #FF1493; }"));
    buttonLayout->addWidget(m_startButton);

    mainLayout->addLayout(buttonLayout);
    mainLayout->setAlignment(buttonLayout, Qt::AlignCenter);

    setLayout(mainLayout);
}

void StartWidget::setupConnections()
{
    connect(m_typeButtonGroup, QOverload<int>::of(&QButtonGroup::buttonClicked),
            this, &StartWidget::updatePreview);
    connect(m_startButton, &QPushButton::clicked, this, &StartWidget::onStartClicked);
    connect(m_continueButton, &QPushButton::clicked, this, &StartWidget::onContinueClicked);
}
