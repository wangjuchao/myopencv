#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>
#include <opencv2/opencv.hpp>

#include "imageprocessorthread.h"
#include "videocapturethread.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
	Q_OBJECT

public:
	explicit MainWindow(QWidget *parent = nullptr);
	~MainWindow();

private slots:
	void on_btnOpen_clicked();
	void on_btnSave_clicked();
	void on_btnGray_clicked();             // 灰度化
    void on_btnBlur_clicked();             // 高斯模糊
    void on_btnEdge_clicked();             // 边缘检测
    void on_btnBinary_clicked();           // 二值化
    void on_btnReset_clicked();            // 恢复原图
    void on_sliderBrightness_valueChanged(int value);  // 亮度调节
    void on_sliderContrast_valueChanged(int value);    // 对比度调节
    void on_btnRotateLeft_clicked();       // 左旋90度
    void on_btnRotateRight_clicked();      // 右旋90度
    void on_btnFlipH_clicked();            // 水平翻转
    void on_btnFlipV_clicked();            // 垂直翻转
	void on_btnOpenVideo_clicked();  // 打开视频文件
	void on_btnOpenFolder_clicked();  // 打开图片文件夹（新增）
    void on_btnStartCamera_clicked();      // 启动摄像头
    void on_btnStop_clicked();             // 停止


// ========== 处理模式切换 ==========
    void on_btnOriginalVideo_clicked();
    void on_btnGrayVideo_clicked();
    void on_btnBlurVideo_clicked();
    void on_btnEdgeVideo_clicked();
    void on_btnBinaryVideo_clicked();
    void on_btnSharpenVideo_clicked();
    void on_btnMosaicVideo_clicked();



        // 参数滑块
    void on_sliderParam_valueChanged(int value);

     // 接收处理后的帧
    void onFrameProcessed(const QImage &image, int processTimeMs);
    void onFpsUpdated(int fps);
    



private:
	Ui::MainWindow *ui;

	cv::Mat m_originalImage;    // 原始图像
    cv::Mat m_currentImage;     // 当前处理后的图像
    QString m_filePath;         // 当前文件路径

 	void displayImage(const cv::Mat &image);           // 显示图像到 QLabel
    QImage cvMatToQImage(const cv::Mat &mat);          // cv::Mat 转 QImage
    cv::Mat applyBrightnessContrast(const cv::Mat &src, int brightness, int contrast);

	VideoCaptureThread *m_captureThread = nullptr;
    ImageProcessorThread *m_processorThread = nullptr;

    void startThreads();
    void stopThreads();
};
#endif // MAINWINDOW_H