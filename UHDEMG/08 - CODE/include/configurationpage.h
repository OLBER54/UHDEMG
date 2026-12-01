#pragma once

#include <QWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QTextEdit>

class ConfigurationPage : public QWidget
{
    private:
        QLineEdit *circumference;
        QLineEdit *length;
        QLineEdit *gender;
        QComboBox *sex;
        QLineEdit *age;
        QTextEdit *disorders;

    public:
        ConfigurationPage(QWidget *parent = nullptr);
        bool loadFile(const QString &filePath);
        bool saveFile(const QString &filePath);
};