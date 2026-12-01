#pragma once

#include <QMainWindow>

class MainWindow : public QMainWindow
{
    private:
        int mode; // 0 = Normal, 1 = Demo, 2 = Debug
    
    public:
        // Constructor
        MainWindow();

        // Setter functions
        void setMode(int newMode);

        // Getter functions
        int getMode();
};