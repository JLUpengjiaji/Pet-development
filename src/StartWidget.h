#ifndef STARTWIDGET_H
#define STARTWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QButtonGroup>
#include <QRadioButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>

class StartWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StartWidget(QWidget *parent = nullptr);
    ~StartWidget();

    QString getPetName() const;
    int getPetType() const;
    void setHasSavedPet(bool hasSaved);

signals:
    void startNewPet();
    void continueWithPet();

private slots:
    void onStartClicked();
    void onContinueClicked();
    void updatePreview(int type);

private:
    void setupUI();
    void setupConnections();

    QLabel *m_titleLabel;
    QLabel *m_previewLabel;
    QLabel *m_previewEmojiLabel;

    QGroupBox *m_typeGroup;
    QButtonGroup *m_typeButtonGroup;
    QRadioButton *m_catRadio;
    QRadioButton *m_dogRadio;
    QRadioButton *m_rabbitRadio;

    QLabel *m_nameLabel;
    QLineEdit *m_nameLineEdit;

    QPushButton *m_startButton;
    QPushButton *m_continueButton;

    bool m_hasSavedPet;
};

#endif // STARTWIDGET_H
