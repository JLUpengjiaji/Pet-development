#ifndef PET_H
#define PET_H

#include <QObject>
#include <QString>
#include <QTimer>
#include <QJsonObject>

enum class PetType {
    Cat,
    Dog,
    Rabbit
};

class Pet : public QObject
{
    Q_OBJECT

public:
    explicit Pet(QObject *parent = nullptr);
    ~Pet();

    QString getName() const;
    void setName(const QString &name);

    PetType getType() const;
    void setType(PetType type);
    QString getTypeString() const;
    QString getEmoji() const;

    int getLevel() const;
    void setLevel(int level);

    int getHunger() const;
    void setHunger(int hunger);

    int getCleanliness() const;
    void setCleanliness(int cleanliness);

    int getHappiness() const;
    void setHappiness(int happiness);

    int getEnergy() const;
    void setEnergy(int energy);

    int getExperience() const;
    void setExperience(int experience);

    void feed();
    void bath();
    void play();
    void sleep();

    bool loadFromFile(const QString &filePath);
    bool saveToFile(const QString &filePath);

    void startStatusDecay();
    void stopStatusDecay();

signals:
    void statusChanged();
    void message(const QString &msg);
    void levelUp(int newLevel);

private slots:
    void decayStatus();

private:
    QString m_name;
    PetType m_type;
    int m_level;
    int m_hunger;
    int m_cleanliness;
    int m_happiness;
    int m_energy;
    int m_experience;

    QTimer *m_decayTimer;

    void read(const QJsonObject &json);
    void write(QJsonObject &json) const;
    void checkLevelUp();
};

#endif // PET_H
