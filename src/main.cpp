#include "mainwindow.h"
#include <QApplication>
#include <QLabel>
#include <QPixmap>
#include <QImage>
#include <QDebug>
#include <QDir>
#include <QDateTime>
#include <QTextStream>
#include <QFile>
#include <QTextCodec>
#include <QLocale>
#include <QMessageBox>
#include <QCoreApplication>

#include <opencv2/opencv.hpp>
#include <iostream>


#include <csignal>
void signalHandler(int signal) {
    qDebug() << "Crash signal received:" << signal;
    exit(1);
}


bool firstFlag = true;
void myMessageOutput(QtMsgType type,
                     const QMessageLogContext &context,
                     const QString &msg)
{
    // QByteArray localMsg = msg.toLocal8Bit();
    Q_UNUSED(type);
    Q_UNUSED(context);
    // QtDebugMsg, QtWarningMsg, QtCriticalMsg, QtFatalMsg, QtInfoMsg, QtSystemMsg = QtCriticalMsg
    if (type != QtCriticalMsg && type != QtInfoMsg && type != QtWarningMsg && type != QtDebugMsg)
    {
        return;
    }
    QString PathSymbol = "//";

    QString LogPath = QCoreApplication::applicationDirPath() + PathSymbol + "Log";

    QDir dir;
    if (!dir.exists(LogPath))
    {
        dir.mkdir(LogPath);
    }

    dir = LogPath; //"Log";
    QString time = QDateTime::currentDateTime().toString("yyyy-MM-dd");
    QString path;
    if (QtInfoMsg == type)
    {
        path = dir.filePath("SystemLog" + time + ".log");
    }
    else if (QtCriticalMsg)
    {
        path = dir.filePath("ErrorLog" + time + ".log");
    }
    else if (QtWarningMsg)
    {
        path = dir.filePath("WarningLog" + time + ".log");
    }
    else if (QtDebugMsg)
    {
        path = dir.filePath("DebugLog" + time + ".log");
    }
    else
    {
        path = dir.filePath("CodeLog" + time + ".log");
    };

    QFile file;
    file.setFileName(path);
    file.open(QIODevice::WriteOnly | QIODevice::Append);
    QTextStream text_stream(&file);

    if (firstFlag)
    {
        text_stream << "--"
                    << QDateTime::currentDateTime().toString(
                           "yyyy/MM/dd hh:mm:ss:zzz")
                    << "--"
                    << "\r\n";
        firstFlag = false;
    }

    text_stream << "["
                << QDateTime::currentDateTime().toString(
                       "yyyy/MM/dd hh:mm:ss:zzz")
                << "]  Msg = "
                << "[" << msg << "]  File = [" << context.file
                << "]  Function = [" << context.function << "]  Line = ["
                << context.line << "]\r\n";
    file.close();
}

int main(int argc, char *argv[])
{
	    std::signal(SIGSEGV, signalHandler); 

#if (QT_VERSION <= QT_VERSION_CHECK(5, 0, 0))
#if _MSC_VER
    QTextCodec *codec = QTextCodec::codecForName("gbk");
#else
    QTextCodec *codec = QTextCodec::codecForName("UTF-8");
#endif
    QTextCodec::setCodecForLocale(codec);
    QTextCodec::setCodecForCStrings(codec);
    QTextCodec::setCodecForTr(codec);
#else
    QTextCodec *codec = QTextCodec::codecForName("UTF-8");
    QTextCodec::setCodecForLocale(codec);
#endif

    QTextCodec *codec1 = QTextCodec::codecForName("UTF-8");
    QTextCodec::setCodecForLocale(codec1);

    bool settag = qputenv("QT_IM_MODULE", QByteArray("tgtsml")); // QtInputMethod_GooglePinyin-master
    //    qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));

#ifdef QT_NO_DEBUG_OUTPUT
    qInstallMessageHandler(myMessageOutput); 
    // qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));
#else
    qInstallMessageHandler(myMessageOutput);
#endif


	QApplication app(argc, argv);

    MainWindow w;
    w.show();

    /*
	app.setApplicationName("Qt OpenCV Demo");

	
	QString currentPath = QCoreApplication::applicationDirPath();

	std::cout << "Cuttent Path:" << currentPath.toStdString() << std::endl;

	std::string currentPathStdString = currentPath.toStdString();

	cv::Mat image = cv::imread(currentPathStdString + "/images/cv1.jpeg");
	if (image.empty()) {
		std::cerr << "Read image failed:" << std::endl;
		return -1;
	}


	cv::Mat rgbImage;
	cv::cvtColor(image, rgbImage, cv::COLOR_BGR2RGB);

	
	QImage qImage(rgbImage.data, rgbImage.cols, rgbImage.rows, rgbImage.step, QImage::Format_RGB888);


	QPixmap pixmap = QPixmap::fromImage(qImage);

	QLabel label;
	label.setPixmap(pixmap);
	label.show();
    */

	return app.exec();
}


