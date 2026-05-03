#if _MSC_VER
#pragma execution_character_set("utf-8")
#endif

#include "Pet.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>

Pet::Pet(QObject *parent)
    : QObject(parent)
    , m_name(QStringLiteral(""))
    , m_type(PetType::Cat)
    , m_level(1)
    , m_hunger(80)
    , m_cleanliness(80)
    , m_happiness(80)
    , m_energy(80)
    , m_experience(0)
    , m_decayTimer(new QTimer(this))
{
    connect(m_decayTimer, &QTimer::timeout, this, &Pet::decayStatus);
}

Pet::~Pet()
{
    stopStatusDecay();
}

QString Pet::getName() const
{
    return m_name;
}

void Pet::setName(const QString &name)
{
    m_name = name;
    emit statusChanged();
}

PetType Pet::getType() const
{
    return m_type;
}

void Pet::setType(PetType type)
{
    m_type = type;
    emit statusChanged();
}

QString Pet::getTypeString() const
{
    switch (m_type) {
    case PetType::Cat:
        return QStringLiteral("小猫");
    case PetType::Dog:
        return QStringLiteral("小狗");
    case PetType::Rabbit:
        return QStringLiteral("兔子");
    default:
        return QStringLiteral("未知");
    }
}

QString Pet::getEmoji() const
{
    switch (m_type) {
    case PetType::Cat:
        return QStringLiteral("🐱");
    case PetType::Dog:
        return QStringLiteral("🐶");
    case PetType::Rabbit:
        return QStringLiteral("🐰");
    default:
        return QStringLiteral("🐾");
    }
}

int Pet::getLevel() const
{
    return m_level;
}

void Pet::setLevel(int level)
{
    if (level != m_level) {
        m_level = level;
        emit statusChanged();
    }
}

int Pet::getHunger() const
{
    return m_hunger;
}

void Pet::setHunger(int hunger)
{
    m_hunger = qBound(0, hunger, 100);
    emit statusChanged();
}

int Pet::getCleanliness() const
{
    return m_cleanliness;
}

void Pet::setCleanliness(int cleanliness)
{
    m_cleanliness = qBound(0, cleanliness, 100);
    emit statusChanged();
}

int Pet::getHappiness() const
{
    return m_happiness;
}

void Pet::setHappiness(int happiness)
{
    m_happiness = qBound(0, happiness, 100);
    emit statusChanged();
}

int Pet::getEnergy() const
{
    return m_energy;
}

void Pet::setEnergy(int energy)
{
    m_energy = qBound(0, energy, 100);
    emit statusChanged();
}

int Pet::getExperience() const
{
    return m_experience;
}

void Pet::setExperience(int experience)
{
    m_experience = experience;
    checkLevelUp();
    emit statusChanged();
}

void Pet::feed()
{
    if (m_energy < 10) {
        emit message(QStringLiteral("宠物太累了，让它先休息一下吧！"));
        return;
    }
    if (m_hunger >= 100) {
        emit message(QStringLiteral("宠物已经吃饱啦，不需要再喂了！"));
        return;
    }

    setHunger(m_hunger + 30);
    setHappiness(m_happiness + 10);
    setEnergy(m_energy - 10);
    setExperience(m_experience + 5);

    emit message(QStringLiteral("宠物吃饱啦！喵呜~ 😋"));
}

void Pet::bath()
{
    if (m_energy < 10) {
        emit message(QStringLiteral("宠物太累了，让它先休息一下吧！"));
        return;
    }
    if (m_cleanliness >= 100) {
        emit message(QStringLiteral("宠物已经很干净了，不需要再洗澡了！"));
        return;
    }

    setCleanliness(m_cleanliness + 40);
    setHappiness(m_happiness + 5);
    setEnergy(m_energy - 15);
    setExperience(m_experience + 5);

    emit message(QStringLiteral("宠物洗得干干净净！🛁"));
}

void Pet::play()
{
    if (m_energy < 20) {
        emit message(QStringLiteral("宠物太累了，让它先休息一下吧！"));
        return;
    }

    setHappiness(m_happiness + 30);
    setHunger(m_hunger - 15);
    setCleanliness(m_cleanliness - 10);
    setEnergy(m_energy - 25);
    setExperience(m_experience + 10);

    emit message(QStringLiteral("宠物玩得很开心！🎉"));
}

void Pet::sleep()
{
    if (m_energy >= 100) {
        emit message(QStringLiteral("宠物已经休息好了，精力充沛！"));
        return;
    }

    setEnergy(m_energy + 50);
    setHappiness(m_happiness + 5);

    emit message(QStringLiteral("宠物美美地睡了一觉，恢复了体力！😴"));
}

bool Pet::loadFromFile(const QString &filePath)
{
    QFile loadFile(filePath);

    if (!loadFile.open(QIODevice::ReadOnly)) {
        qWarning() << "Couldn't open save file.";
        return false;
    }

    QByteArray saveData = loadFile.readAll();
    QJsonDocument loadDoc(QJsonDocument::fromJson(saveData));

    read(loadDoc.object());

    return true;
}

bool Pet::saveToFile(const QString &filePath)
{
    QFile saveFile(filePath);

    if (!saveFile.open(QIODevice::WriteOnly)) {
        qWarning() << "Couldn't open save file.";
        return false;
    }

    QJsonObject petObject;
    write(petObject);
    QJsonDocument saveDoc(petObject);
    saveFile.write(saveDoc.toJson());

    return true;
}

void Pet::startStatusDecay()
{
    m_decayTimer->start(30000);
}

void Pet::stopStatusDecay()
{
    m_decayTimer->stop();
}

void Pet::decayStatus()
{
    setHunger(m_hunger - 5);
    setCleanliness(m_cleanliness - 3);
    setHappiness(m_happiness - 2);
}

void Pet::read(const QJsonObject &json)
{
    m_name = json["name"].toString();
    
    QString typeStr = json["type"].toString();
    if (typeStr == "Cat")
        m_type = PetType::Cat;
    else if (typeStr == "Dog")
        m_type = PetType::Dog;
    else if (typeStr == "Rabbit")
        m_type = PetType::Rabbit;
    else
        m_type = PetType::Cat;

    m_level = json["level"].toInt();
    m_hunger = json["hunger"].toInt();
    m_cleanliness = json["cleanliness"].toInt();
    m_happiness = json["happiness"].toInt();
    m_energy = json["energy"].toInt();
    m_experience = json["experience"].toInt();
}

void Pet::write(QJsonObject &json) const
{
    json["name"] = m_name;
    
    QString typeStr;
    switch (m_type) {
    case PetType::Cat:
        typeStr = "Cat";
        break;
    case PetType::Dog:
        typeStr = "Dog";
        break;
    case PetType::Rabbit:
        typeStr = "Rabbit";
        break;
    default:
        typeStr = "Cat";
    }
    json["type"] = typeStr;

    json["level"] = m_level;
    json["hunger"] = m_hunger;
    json["cleanliness"] = m_cleanliness;
    json["happiness"] = m_happiness;
    json["energy"] = m_energy;
    json["experience"] = m_experience;
}

void Pet::checkLevelUp()
{
    int expNeeded = m_level * 100;
    while (m_experience >= expNeeded) {
        m_experience -= expNeeded;
        m_level++;
        expNeeded = m_level * 100;
        emit levelUp(m_level);
    }
}
