#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QImage>
#include <QPixmap>

MainWindow::MainWindow(QWidget *parent) :
	QMainWindow(parent),
	ui(new Ui::MainWindow)
{
	ui->setupUi(this);
	
    setWindowTitle("Qt + OpenCV 多线程实时处理");
    resize(1400, 900);

    // 参数滑块范围
    ui->sliderParam->setRange(1, 50);
    ui->sliderParam->setValue(15);

   // 连接信号槽
    connect(ui->sliderParam, &QSlider::valueChanged, this, &MainWindow::on_sliderParam_valueChanged);


}

MainWindow::~MainWindow()
{
    stopThreads();
    delete ui;
}
void MainWindow::startThreads()
{
    // 创建采集线程
    m_captureThread = new VideoCaptureThread(this);
    connect(m_captureThread, &VideoCaptureThread::fpsUpdated, 
            this, &MainWindow::onFpsUpdated);

    connect(m_captureThread, &VideoCaptureThread::sourceChanged,
        this, [this](const QString &info) {
                ui->labelSource->setText(info);
    });
    
    // 创建处理线程
    m_processorThread = new ImageProcessorThread(m_captureThread, this);
    connect(m_processorThread, &ImageProcessorThread::frameProcessed,
            this, &MainWindow::onFrameProcessed);
    
    // 启动处理线程（先启动，等待数据）
    m_processorThread->start();
}
void MainWindow::stopThreads()
{
    if (m_captureThread) {
        m_captureThread->stopCapture();
        m_captureThread->wait(2000);
        delete m_captureThread;
        m_captureThread = nullptr;
    }
    
    if (m_processorThread) {
        m_processorThread->stopProcessing();
        m_processorThread->wait(2000);
        delete m_processorThread;
        m_processorThread = nullptr;
    }
}
// ========== 启动摄像头 ==========
void MainWindow::on_btnStartCamera_clicked()
{
    stopThreads();
    startThreads();
    
    m_captureThread->startCamera(SOURCE_CAMERA);  // 默认摄像头
    
    ui->btnStartCamera->setEnabled(false);
    ui->btnOpenVideo->setEnabled(false);
    ui->btnOpenFolder->setEnabled(false);
    ui->btnStop->setEnabled(true);
}



// ========== 核心转换函数：cv::Mat → QImage ==========
QImage MainWindow::cvMatToQImage(const cv::Mat &mat)
{
    switch (mat.type()) {
        // 8位 3通道 BGR → RGB
        case CV_8UC3: {
            cv::Mat rgb;
            cv::cvtColor(mat, rgb, cv::COLOR_BGR2RGB);
            return QImage(rgb.data, rgb.cols, rgb.rows, rgb.step, QImage::Format_RGB888).copy();
        }
        // 8位 4通道 BGRA → RGBA
        case CV_8UC4: {
            cv::Mat rgba;
            cv::cvtColor(mat, rgba, cv::COLOR_BGRA2RGBA);
            return QImage(rgba.data, rgba.cols, rgba.rows, rgba.step, QImage::Format_RGBA8888).copy();
        }
        // 8位 单通道 灰度
        case CV_8UC1: {
            return QImage(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_Grayscale8).copy();
        }
        default:
            throw std::runtime_error("不支持的图像格式");
    }
}

// ========== 显示图像到 QLabel ==========
void MainWindow::displayImage(const cv::Mat &image)
{
    if (image.empty()) return;
    
    QImage qImage = cvMatToQImage(image);
    
    // 获取 QLabel 的大小，按比例缩放
    QSize labelSize = ui->labelImage->size();
    QPixmap pixmap = QPixmap::fromImage(qImage).scaled(
        labelSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    
    ui->labelImage->setPixmap(pixmap);
    ui->labelImage->setAlignment(Qt::AlignCenter);
    
    // 显示图像信息
    QString info = QString("尺寸: %1 x %2 | 通道: %3")
        .arg(image.cols).arg(image.rows).arg(image.channels());
    ui->statusBar->showMessage(info);
}

// ========== 亮度对比度调整 ==========
cv::Mat MainWindow::applyBrightnessContrast(const cv::Mat &src, int brightness, int contrast)
{
    double alpha = 1.0 + contrast / 100.0;  // 对比度系数
    double beta = brightness;                // 亮度偏移
    
    cv::Mat dst;
    src.convertTo(dst, CV_8UC3, alpha, beta);
    return dst;
}

// ========== 打开图片 ==========
void MainWindow::on_btnOpen_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, 
        "打开图片", "", 
        "图片文件 (*.jpg *.jpeg *.png *.bmp *.tiff *.webp);;所有文件 (*.*)");
    
    if (fileName.isEmpty()) return;
    
    m_filePath = fileName;
    
    // OpenCV 读取图像（默认 BGR 格式）
    m_originalImage = cv::imread(fileName.toStdString());
    
    if (m_originalImage.empty()) {
        QMessageBox::warning(this, "错误", "无法打开图片！");
        return;
    }
    
    m_currentImage = m_originalImage.clone();
    
    // 重置滑块
    ui->sliderBrightness->setValue(0);
    ui->sliderContrast->setValue(0);
    
    displayImage(m_currentImage);
}

// ========== 保存图片 ==========
void MainWindow::on_btnSave_clicked()
{
    if (m_currentImage.empty()) {
        QMessageBox::warning(this, "提示", "没有可保存的图像！");
        return;
    }
    
    QString fileName = QFileDialog::getSaveFileName(this,
        "保存图片", "",
        "PNG (*.png);;JPEG (*.jpg *.jpeg);;BMP (*.bmp)");
    
    if (fileName.isEmpty()) return;
    
    bool success = cv::imwrite(fileName.toStdString(), m_currentImage);
    
    if (success) {
        QMessageBox::information(this, "成功", "图片保存成功！");
    } else {
        QMessageBox::warning(this, "错误", "保存失败！");
    }
}

// ========== 灰度化 ==========
void MainWindow::on_btnGray_clicked()
{
    if (m_originalImage.empty()) return;
    
    cv::cvtColor(m_originalImage, m_currentImage, cv::COLOR_BGR2GRAY);
    // 转回 3 通道以便统一处理（可选）
    cv::cvtColor(m_currentImage, m_currentImage, cv::COLOR_GRAY2BGR);
    
    displayImage(m_currentImage);
}

// ========== 高斯模糊 ==========
void MainWindow::on_btnBlur_clicked()
{
    if (m_originalImage.empty()) return;
    
    cv::GaussianBlur(m_originalImage, m_currentImage, cv::Size(15, 15), 0);
    displayImage(m_currentImage);
}

// ========== 边缘检测（Canny） ==========
void MainWindow::on_btnEdge_clicked()
{
    if (m_originalImage.empty()) return;
    
    cv::Mat gray, edges;
    cv::cvtColor(m_originalImage, gray, cv::COLOR_BGR2GRAY);
    cv::Canny(gray, edges, 50, 150);
    
    // 边缘图是单通道，转回 3 通道显示
    cv::cvtColor(edges, m_currentImage, cv::COLOR_GRAY2BGR);
    displayImage(m_currentImage);
}

// ========== 二值化 ==========
void MainWindow::on_btnBinary_clicked()
{
    if (m_originalImage.empty()) return;
    
    cv::Mat gray, binary;
    cv::cvtColor(m_originalImage, gray, cv::COLOR_BGR2GRAY);
    cv::threshold(gray, binary, 128, 255, cv::THRESH_BINARY);
    
    cv::cvtColor(binary, m_currentImage, cv::COLOR_GRAY2BGR);
    displayImage(m_currentImage);
}

// ========== 恢复原图 ==========
void MainWindow::on_btnReset_clicked()
{
    if (m_originalImage.empty()) return;
    
    m_currentImage = m_originalImage.clone();
    ui->sliderBrightness->setValue(0);
    ui->sliderContrast->setValue(0);
    displayImage(m_currentImage);
}

// ========== 亮度调节 ==========
void MainWindow::on_sliderBrightness_valueChanged(int value)
{
    if (m_originalImage.empty()) return;
    
    int contrast = ui->sliderContrast->value();
    m_currentImage = applyBrightnessContrast(m_originalImage, value, contrast);
    displayImage(m_currentImage);
}

// ========== 对比度调节 ==========
void MainWindow::on_sliderContrast_valueChanged(int value)
{
    if (m_originalImage.empty()) return;
    
    int brightness = ui->sliderBrightness->value();
    m_currentImage = applyBrightnessContrast(m_originalImage, brightness, value);
    displayImage(m_currentImage);
}

// ========== 左旋90度 ==========
void MainWindow::on_btnRotateLeft_clicked()
{
    if (m_currentImage.empty()) return;
    
    cv::rotate(m_currentImage, m_currentImage, cv::ROTATE_90_COUNTERCLOCKWISE);
    displayImage(m_currentImage);
}

// ========== 右旋90度 ==========
void MainWindow::on_btnRotateRight_clicked()
{
    if (m_currentImage.empty()) return;
    
    cv::rotate(m_currentImage, m_currentImage, cv::ROTATE_90_CLOCKWISE);
    displayImage(m_currentImage);
}

// ========== 水平翻转 ==========
void MainWindow::on_btnFlipH_clicked()
{
    if (m_currentImage.empty()) return;
    
    cv::flip(m_currentImage, m_currentImage, 1);  // 1 = 水平翻转
    displayImage(m_currentImage);
}

// ========== 垂直翻转 ==========
void MainWindow::on_btnFlipV_clicked()
{
    if (m_currentImage.empty()) return;
    
    cv::flip(m_currentImage, m_currentImage, 0);  // 0 = 垂直翻转
    displayImage(m_currentImage);
}


// ========== 打开视频文件 ==========
void MainWindow::on_btnOpenVideo_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        "打开视频", "", 
        "视频文件 (*.mp4 *.avi *.mkv *.mov);;所有文件 (*.*)");
    
    if (fileName.isEmpty()) return;
    
    stopThreads();
    startThreads();
    
    m_captureThread->startVideoFile(fileName);
    
    ui->btnStartCamera->setEnabled(false);
    ui->btnOpenVideo->setEnabled(false);
    ui->btnOpenFolder->setEnabled(false);
    ui->btnStop->setEnabled(true);
}
// ========== 处理模式切换 ==========
void MainWindow::on_btnOriginalVideo_clicked()  { if (m_processorThread) m_processorThread->setProcessMode(MODE_NONE); }
void MainWindow::on_btnGrayVideo_clicked()      { if (m_processorThread) m_processorThread->setProcessMode(MODE_GRAY); }
void MainWindow::on_btnBlurVideo_clicked()      { if (m_processorThread) m_processorThread->setProcessMode(MODE_BLUR); }
void MainWindow::on_btnEdgeVideo_clicked()      { if (m_processorThread) m_processorThread->setProcessMode(MODE_EDGE); }
void MainWindow::on_btnBinaryVideo_clicked()    { if (m_processorThread) m_processorThread->setProcessMode(MODE_BINARY); }
void MainWindow::on_btnSharpenVideo_clicked()   { if (m_processorThread) m_processorThread->setProcessMode(MODE_SHARPEN); }
void MainWindow::on_btnMosaicVideo_clicked()    { if (m_processorThread) m_processorThread->setProcessMode(MODE_MOSAIC); }

// ========== 参数调节 ==========
void MainWindow::on_sliderParam_valueChanged(int value)
{
    if (m_processorThread) {
        m_processorThread->setParam(value);
    }
    
    ui->labelParam->setText(QString("参数: %1").arg(value));
}
// ========== 接收处理后的帧并显示 ==========
void MainWindow::onFrameProcessed(const QImage &image, int processTimeMs)
{
    // 在 UI 线程中显示图像
    QPixmap pixmap = QPixmap::fromImage(image).scaled(
        ui->labelVideo->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    
    ui->labelVideo->setPixmap(pixmap);
    
    // 显示处理耗时
    ui->statusBar->showMessage(QString("处理耗时: %1 ms").arg(processTimeMs));
}

// ========== 更新采集帧率 ==========
void MainWindow::onFpsUpdated(int fps)
{
    ui->labelFps->setText(QString("采集 FPS: %1").arg(fps));
}


// ========== 停止 ==========
void MainWindow::on_btnStop_clicked()
{
    stopThreads();
    
    ui->labelVideo->clear();
    ui->labelVideo->setText("点击\"启动摄像头\"或\"打开视频\"或\"打开图片文件夹\"开始");
    
    ui->btnStartCamera->setEnabled(true);
    ui->btnOpenVideo->setEnabled(true);
    ui->btnOpenFolder->setEnabled(true);
    ui->btnStop->setEnabled(false);
}


// ========== 打开图片文件夹（新增）==========
void MainWindow::on_btnOpenFolder_clicked()
{
    QString folderPath = QFileDialog::getExistingDirectory(this,
        "选择图片文件夹", "",
        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
    
    if (folderPath.isEmpty()) return;
    
    stopThreads();
    startThreads();
    
    // 设置 10fps 轮播，可调整
    m_captureThread->startImageFolder(folderPath, 10);
    
    ui->btnStartCamera->setEnabled(false);
    ui->btnOpenVideo->setEnabled(false);
    ui->btnOpenFolder->setEnabled(false);
    ui->btnStop->setEnabled(true);
}

