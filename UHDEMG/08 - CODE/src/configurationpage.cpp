#include <QFile>
#include <QTextStream>
#include <QMap>
#include <QSaveFile>
#include <QFormLayout>

#include "configurationpage.h"

ConfigurationPage::ConfigurationPage(QWidget *parent) : QWidget(parent)
{
    circumference = new QLineEdit(this);
    length = new QLineEdit(this);
    gender = new QLineEdit(this);
    sex = new QComboBox(this);
    age = new QLineEdit(this);
    disorders = new QTextEdit(this);

    sex->addItems({"Male", "Female", "Other"});
    sex->setCurrentIndex(-1);

    QFormLayout *layout = new QFormLayout(this);

    layout->addRow("Forearm circumference (mm)", circumference);
    layout->addRow("Forearm length (mm)", length);
    layout->addRow("Gender", gender);
    layout->addRow("Sex", sex);
    layout->addRow("Age", age);
    layout->addRow("Neurological disorders / sickness", disorders);
}


bool ConfigurationPage::loadFile(const QString &filePath)
{
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream stream(&file);
    QMap<QString, QString> data;

    while (!stream.atEnd()) {
        QString line = stream.readLine();

        int separator = line.indexOf('=');

        if (separator != -1) {
            QString key = line.left(separator).trimmed();
            QString value = line.mid(separator + 1).trimmed();

            data[key] = value;
        }
    }

    if (stream.status() != QTextStream::Ok || data.isEmpty()) {
        return false;
    }

    circumference->setText(data.value("forearm_circumference_mm"));
    length->setText(data.value("forearm_length_mm"));
    gender->setText(data.value("gender"));
    sex->setCurrentIndex(sex->findText(data.value("sex")));
    age->setText(data.value("age"));
    disorders->setPlainText(data.value("neurological_disorders"));

    return true;
}


bool ConfigurationPage::saveFile(const QString &filePath)
{
    QSaveFile file(filePath);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream stream(&file);

    stream << "forearm_circumference_mm=" << circumference->text() << "\n";
    stream << "forearm_length_mm=" << length->text() << "\n";
    stream << "gender=" << gender->text() << "\n";
    stream << "sex=" << sex->currentText() << "\n";
    stream << "age=" << age->text() << "\n";

    QString disorderText = disorders->toPlainText();
    disorderText.replace("\n", "; ");

    stream << "neurological_disorders=" << disorderText << "\n";

    stream.flush();

    if (stream.status() != QTextStream::Ok) {
        return false;
    }

    return file.commit();
}