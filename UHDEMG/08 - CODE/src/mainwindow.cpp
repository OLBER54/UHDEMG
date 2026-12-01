#include <QApplication>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QActionGroup>
#include <QFileDialog>
#include <QMessageBox>
#include <QDir>
#include <QFileInfo>

#include "mainwindow.h"
#include "configurationpage.h"

// Constructor
MainWindow::MainWindow()
{
    resize(1280, 720);
    setWindowTitle(QApplication::translate("toplevel", "UHDEMG"));
    
    // Menu creation
    // File menu
    QMenu *fileMenu = menuBar()->addMenu("File");

    // First submenu
    QMenu *option1Menu = fileMenu->addMenu("Configuration");
    QAction *newConfig = option1Menu->addAction("New file");
    QAction *openConfig = option1Menu->addAction("Open file");
    QAction *saveConfig = option1Menu->addAction("Save file");

    connect(newConfig, &QAction::triggered, this, [this]() { setCentralWidget(new ConfigurationPage(this)); });

    connect(openConfig, &QAction::triggered, this, [this]() {
        QString filePath = QFileDialog::getOpenFileName(
            this,
            "Open configuration",
            "data/config",
            "Text files (*.txt)"
        );

        if (filePath.isEmpty()) {
            return;
        }

        ConfigurationPage *page = new ConfigurationPage(this);

        if (page->loadFile(filePath)) {
            setCentralWidget(page);
        } else {
            delete page;

            QMessageBox::warning(
                this,
                "Error",
                "Could not load the configuration file."
            );
        }
    });

    connect(saveConfig, &QAction::triggered, this, [this]() {
        ConfigurationPage *page =
            dynamic_cast<ConfigurationPage *>(centralWidget());

        if (page == nullptr) {
            QMessageBox::warning(this, "Error", "No configuration is open.");
            return;
        }

        QFileDialog dialog(this, "Save configuration", "data/config");
        dialog.setAcceptMode(QFileDialog::AcceptSave);
        dialog.setNameFilter("Text files (*.txt)");
        dialog.setDefaultSuffix("txt");

        if (dialog.exec() != QDialog::Accepted) {
            return;
        }

        QString filePath = dialog.selectedFiles().first();

        if (QFileInfo(filePath).absoluteDir() != QDir("data/config")) {
            QMessageBox::warning(this, "Error", "Save the file in data/config.");
            return;
        }

        if (!page->saveFile(filePath)) {
            QMessageBox::warning(this, "Error", "Could not save the configuration.");
        }
    });

    // Second submenu
    QMenu *option2Menu = fileMenu->addMenu("Inventory");
    option2Menu->addAction("New file");
    option2Menu->addAction("Open file");
    option2Menu->addAction("Save file");

    // FPGA menu
    QMenu *fpgaMenu = menuBar()->addMenu("FPGA");
    fpgaMenu->addAction("Option 1");
    fpgaMenu->addAction("Option 2");
    fpgaMenu->addAction("Option 3");

    // Mode menu
    QMenu *modeMenu = menuBar()->addMenu("Mode");

    QActionGroup *modeGroup = new QActionGroup(this);
    modeGroup->setExclusive(true);

    QAction *mode1 = modeMenu->addAction("Normal");
    QAction *mode2 = modeMenu->addAction("Demo");
    QAction *mode3 = modeMenu->addAction("Debug");

    mode1->setCheckable(true);
    mode2->setCheckable(true);
    mode3->setCheckable(true);

    modeGroup->addAction(mode1);
    modeGroup->addAction(mode2);
    modeGroup->addAction(mode3);

    mode1->setChecked(true);

    setMode(0);

    connect(mode1, &QAction::triggered, this, [this]() { setMode(0); });
    connect(mode2, &QAction::triggered, this, [this]() { setMode(1); });
    connect(mode3, &QAction::triggered, this, [this]() { setMode(2); });

    // Acquisition menu
    QMenu *acquisitionMenu = menuBar()->addMenu("Acquisition");
    acquisitionMenu->addAction("Option 1");
    acquisitionMenu->addAction("Option 2");
    acquisitionMenu->addAction("Option 3");

    // View menu
    QMenu *viewMenu = menuBar()->addMenu("View");
    viewMenu->addAction("Option 1");
    viewMenu->addAction("Option 2");
    viewMenu->addAction("Option 3");

    // Help menu
    QMenu *helpMenu = menuBar()->addMenu("Help");
    helpMenu->addAction("Option 1");
    helpMenu->addAction("Option 2");
    helpMenu->addAction("Option 3");
}

// Setter functions
void MainWindow::setMode(int newMode)
{
    mode = newMode;

    if (getMode() == 0) { qDebug() << "Current mode: Normal"; } 
    else if (getMode() == 1) { qDebug() << "Current mode: Demo"; } 
    else if (getMode() == 2) { qDebug() << "Current mode: Debug"; } 
    else { qDebug() << "Invalid mode selected"; }
}

// Getter functions
int MainWindow::getMode()
{
    return mode;
}
