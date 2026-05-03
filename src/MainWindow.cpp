#include "MainWindow.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QMessageBox>
#include <QPalette>
#include <QColor>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_stackedWidget(new QStackedWidget(this))
    , m_startWidget(new StartWidget(this))
    , m_mainWidget(new MainWidget(this))
    , m_pet(nullptr)
    , m_hasSavedPet(false)
{
    setupUI();
    setupConnections();

    m_hasSavedPet = checkSavedData();
    m_startWidget->setHasSavedPet(m_hasSavedPet);
}

MainWindow::~MainWindow()
{
    if (m_pet) {
        savePetData();
        m_pet->stopStatusDecay();
        delete m_pet;
    }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (m_pet) {
        savePetData();
        m_pet->stopStatusDecay();
    }
    QMainWindow::closeEvent(event);
}

void MainWindow::onStartNewPet()
{
    QString petName = m_startWidget->getPetName();
    if (petName.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入宠物名字！");
        return;
    }

    int petType = m_startWidget->getPetType();

    if (m_pet) {
        m_pet->stopStatusDecay();
        delete m_pet;
    }

    m_pet = new Pet(this);
    m_pet->setName(petName);

    switch (petType) {
    case 0:
        m_pet->setType(PetType::Cat);
        break;
    case 1:
        m_pet->setType(PetType::Dog);
        break;
    case 2:
        m_pet->setType(PetType::Rabbit);
        break;
    default:
        m_pet->setType(PetType::Cat);
    }

    m_mainWidget->setPet(m_pet);
    m_stackedWidget->setCurrentWidget(m_mainWidget);

    m_pet->startStatusDecay();

    QMessageBox::information(this, "恭喜！", QString("🎉 恭喜您成功领养了一只%s！\n名字：%s").arg(m_pet->getTypeString(), petName));
}

void MainWindow::onContinueWithPet()
{
    if (m_pet) {
        m_pet->stopStatusDecay();
        delete m_pet;
    }

    m_pet = new Pet(this);
    QString savePath = getSaveFilePath();

    if (m_pet->loadFromFile(savePath)) {
        m_mainWidget->setPet(m_pet);
        m_stackedWidget->setCurrentWidget(m_mainWidget);
        m_pet->startStatusDecay();
    } else {
        QMessageBox::critical(this, "错误", "无法加载存档数据！");
        delete m_pet;
        m_pet = nullptr;
    }
}

void MainWindow::onBackToStart()
{
    if (m_pet) {
        savePetData();
        m_pet->stopStatusDecay();
        delete m_pet;
        m_pet = nullptr;
    }

    m_hasSavedPet = checkSavedData();
    m_startWidget->setHasSavedPet(m_hasSavedPet);
    m_stackedWidget->setCurrentWidget(m_startWidget);
}

void MainWindow::setupUI()
{
    setWindowTitle("云养宠物");
    setMinimumSize(600, 700);

    QPalette pal = palette();
    pal.setColor(QPalette::Window, QColor(255, 240, 245));
    setPalette(pal);

    m_stackedWidget->addWidget(m_startWidget);
    m_stackedWidget->addWidget(m_mainWidget);
    m_stackedWidget->setCurrentWidget(m_startWidget);

    setCentralWidget(m_stackedWidget);
}

void MainWindow::setupConnections()
{
    connect(m_startWidget, &StartWidget::startNewPet, this, &MainWindow::onStartNewPet);
    connect(m_startWidget, &StartWidget::continueWithPet, this, &MainWindow::onContinueWithPet);
    connect(m_mainWidget, &MainWidget::backToStart, this, &MainWindow::onBackToStart);
}

bool MainWindow::checkSavedData()
{
    QString savePath = getSaveFilePath();
    QFile saveFile(savePath);
    return saveFile.exists();
}

QString MainWindow::getSaveFilePath()
{
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(dataPath);

    if (!dir.exists()) {
        dir.mkpath(".");
    }

    return dir.filePath("pet_save.json");
}

void MainWindow::savePetData()
{
    if (!m_pet)
        return;

    QString savePath = getSaveFilePath();
    if (!m_pet->saveToFile(savePath)) {
        QMessageBox::warning(this, "警告", "无法保存宠物数据！");
    }
}
