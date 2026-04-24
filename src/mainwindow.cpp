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
	
}

MainWindow::~MainWindow()
{
    delete ui;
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