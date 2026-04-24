/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QWidget *widget;
    QGridLayout *gridLayout_2;
    QHBoxLayout *horizontalLayout;
    QWidget *widget1;
    QVBoxLayout *verticalLayout;
    QPushButton *btnOpen;
    QPushButton *btnSave;
    QPushButton *btnReset;
    QPushButton *btnGray;
    QPushButton *btnBlur;
    QPushButton *btnEdge;
    QPushButton *btnBinary;
    QPushButton *btnRotateLeft;
    QPushButton *btnRotateRight;
    QPushButton *btnFlipH;
    QPushButton *btnFlipV;
    QSpacerItem *verticalSpacer;
    QLabel *labelImage;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label;
    QSlider *sliderBrightness;
    QLabel *label_2;
    QSlider *sliderContrast;
    QMenuBar *menubar;
    QToolBar *toolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(947, 727);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        widget = new QWidget(centralwidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        gridLayout_2 = new QGridLayout(widget);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        widget1 = new QWidget(widget);
        widget1->setObjectName(QString::fromUtf8("widget1"));
        widget1->setMaximumSize(QSize(150, 16777215));
        verticalLayout = new QVBoxLayout(widget1);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        btnOpen = new QPushButton(widget1);
        btnOpen->setObjectName(QString::fromUtf8("btnOpen"));

        verticalLayout->addWidget(btnOpen);

        btnSave = new QPushButton(widget1);
        btnSave->setObjectName(QString::fromUtf8("btnSave"));

        verticalLayout->addWidget(btnSave);

        btnReset = new QPushButton(widget1);
        btnReset->setObjectName(QString::fromUtf8("btnReset"));

        verticalLayout->addWidget(btnReset);

        btnGray = new QPushButton(widget1);
        btnGray->setObjectName(QString::fromUtf8("btnGray"));

        verticalLayout->addWidget(btnGray);

        btnBlur = new QPushButton(widget1);
        btnBlur->setObjectName(QString::fromUtf8("btnBlur"));

        verticalLayout->addWidget(btnBlur);

        btnEdge = new QPushButton(widget1);
        btnEdge->setObjectName(QString::fromUtf8("btnEdge"));

        verticalLayout->addWidget(btnEdge);

        btnBinary = new QPushButton(widget1);
        btnBinary->setObjectName(QString::fromUtf8("btnBinary"));

        verticalLayout->addWidget(btnBinary);

        btnRotateLeft = new QPushButton(widget1);
        btnRotateLeft->setObjectName(QString::fromUtf8("btnRotateLeft"));

        verticalLayout->addWidget(btnRotateLeft);

        btnRotateRight = new QPushButton(widget1);
        btnRotateRight->setObjectName(QString::fromUtf8("btnRotateRight"));

        verticalLayout->addWidget(btnRotateRight);

        btnFlipH = new QPushButton(widget1);
        btnFlipH->setObjectName(QString::fromUtf8("btnFlipH"));

        verticalLayout->addWidget(btnFlipH);

        btnFlipV = new QPushButton(widget1);
        btnFlipV->setObjectName(QString::fromUtf8("btnFlipV"));

        verticalLayout->addWidget(btnFlipV);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        horizontalLayout->addWidget(widget1);

        labelImage = new QLabel(widget);
        labelImage->setObjectName(QString::fromUtf8("labelImage"));
        labelImage->setMinimumSize(QSize(800, 600));
        labelImage->setStyleSheet(QString::fromUtf8("background-color: #2b2b2b;\n"
"border: 1px solid #555;"));

        horizontalLayout->addWidget(labelImage);


        gridLayout_2->addLayout(horizontalLayout, 0, 1, 1, 1);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label = new QLabel(widget);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_2->addWidget(label);

        sliderBrightness = new QSlider(widget);
        sliderBrightness->setObjectName(QString::fromUtf8("sliderBrightness"));
        sliderBrightness->setMaximum(100);
        sliderBrightness->setOrientation(Qt::Horizontal);

        horizontalLayout_2->addWidget(sliderBrightness);

        label_2 = new QLabel(widget);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_2->addWidget(label_2);

        sliderContrast = new QSlider(widget);
        sliderContrast->setObjectName(QString::fromUtf8("sliderContrast"));
        sliderContrast->setOrientation(Qt::Horizontal);

        horizontalLayout_2->addWidget(sliderContrast);


        gridLayout_2->addLayout(horizontalLayout_2, 1, 1, 1, 1);


        gridLayout->addWidget(widget, 0, 0, 1, 1);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 947, 23));
        MainWindow->setMenuBar(menubar);
        toolBar = new QToolBar(MainWindow);
        toolBar->setObjectName(QString::fromUtf8("toolBar"));
        MainWindow->addToolBar(Qt::TopToolBarArea, toolBar);
        statusBar = new QStatusBar(MainWindow);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        MainWindow->setStatusBar(statusBar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "MainWindow", nullptr));
        btnOpen->setText(QApplication::translate("MainWindow", "\346\211\223\345\274\200\345\233\276\347\211\207", nullptr));
        btnSave->setText(QApplication::translate("MainWindow", "\344\277\235\345\255\230\345\233\276\347\211\207", nullptr));
        btnReset->setText(QApplication::translate("MainWindow", "\346\201\242\345\244\215\345\216\237\345\233\276", nullptr));
        btnGray->setText(QApplication::translate("MainWindow", "\347\201\260\345\272\246\345\214\226", nullptr));
        btnBlur->setText(QApplication::translate("MainWindow", "\351\253\230\346\226\257\346\250\241\347\263\212", nullptr));
        btnEdge->setText(QApplication::translate("MainWindow", "\350\276\271\347\274\230\346\243\200\346\265\213", nullptr));
        btnBinary->setText(QApplication::translate("MainWindow", "\344\272\214\345\200\274\345\214\226", nullptr));
        btnRotateLeft->setText(QApplication::translate("MainWindow", "\345\267\246\346\227\21390\345\272\246", nullptr));
        btnRotateRight->setText(QApplication::translate("MainWindow", "\345\217\263\346\227\21390\345\272\246", nullptr));
        btnFlipH->setText(QApplication::translate("MainWindow", "\346\260\264\345\271\263\347\277\273\350\275\254", nullptr));
        btnFlipV->setText(QApplication::translate("MainWindow", "\345\236\202\347\233\264\347\277\273\350\275\254", nullptr));
        labelImage->setText(QString());
        label->setText(QApplication::translate("MainWindow", "\344\272\256\345\272\246:", nullptr));
        label_2->setText(QApplication::translate("MainWindow", "\345\257\271\346\257\224\345\272\246:", nullptr));
        toolBar->setWindowTitle(QApplication::translate("MainWindow", "toolBar", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
