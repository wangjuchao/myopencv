#include "imageprocessorthread.h"
#include <QDebug>
#include <QImage>
#include <QElapsedTimer>

ImageProcessorThread::ImageProcessorThread(VideoCaptureThread *captureThread, QObject *parent)
    : QThread(parent)
    , m_captureThread(captureThread)
{
}

ImageProcessorThread::~ImageProcessorThread()
{
    stopProcessing();
    wait(3000);
}

void ImageProcessorThread::setProcessMode(ProcessMode mode)
{
    QMutexLocker locker(&m_mutex);
    m_mode = mode;
}

void ImageProcessorThread::setParam(int param)
{
    QMutexLocker locker(&m_mutex);
    m_param = param;
}

void ImageProcessorThread::stopProcessing()
{
    QMutexLocker locker(&m_mutex);
    m_isRunning = false;
}

cv::Mat ImageProcessorThread::processImage(const cv::Mat &src)
{
    QMutexLocker locker(&m_mutex);
    ProcessMode mode = m_mode;
    int param = m_param;
    locker.unlock();  // 解锁，避免处理时阻塞 setMode
    
    if (src.empty()) return cv::Mat();
    
    cv::Mat dst;
    
    switch (mode) {
        case MODE_NONE:
            dst = src.clone();
            break;
            
        case MODE_GRAY: {
            cv::Mat gray;
            cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
            cv::cvtColor(gray, dst, cv::COLOR_GRAY2BGR);
            break;
        }
        
        case MODE_BLUR:
            cv::GaussianBlur(src, dst, cv::Size(param * 2 + 1, param * 2 + 1), 0);
            break;
            
        case MODE_EDGE: {
            cv::Mat gray, edges;
            cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
            cv::Canny(gray, edges, param, param * 3);
            cv::cvtColor(edges, dst, cv::COLOR_GRAY2BGR);
            break;
        }
        
        case MODE_BINARY: {
            cv::Mat gray;
            cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
            cv::threshold(gray, dst, param, 255, cv::THRESH_BINARY);
            cv::cvtColor(dst, dst, cv::COLOR_GRAY2BGR);
            break;
        }
        
        case MODE_SHARPEN: {
            cv::Mat kernel = (cv::Mat_<float>(3, 3) << 
                0, -1, 0,
                -1, 5, -1,
                0, -1, 0);
            cv::filter2D(src, dst, CV_8UC3, kernel);
            break;
        }
        
        case MODE_MOSAIC: {
            dst = src.clone();
            int blockSize = param > 0 ? param : 10;
            for (int y = 0; y < dst.rows; y += blockSize) {
                for (int x = 0; x < dst.cols; x += blockSize) {
                    cv::Rect rect(x, y, 
                        std::min(blockSize, dst.cols - x),
                        std::min(blockSize, dst.rows - y));
                    cv::Scalar color = cv::mean(dst(rect));
                    dst(rect) = color;
                }
            }
            break;
        }
        
        default:
            dst = src.clone();
    }
    
    return dst;
}

QImage ImageProcessorThread::cvMatToQImage(const cv::Mat &mat)
{
    switch (mat.type()) {
        case CV_8UC3: {
            cv::Mat rgb;
            cv::cvtColor(mat, rgb, cv::COLOR_BGR2RGB);
            return QImage(rgb.data, rgb.cols, rgb.rows, rgb.step, QImage::Format_RGB888).copy();
        }
        case CV_8UC1:
            return QImage(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_Grayscale8).copy();
        default:
            return QImage();
    }
}

void ImageProcessorThread::run()
{
    m_isRunning = true;
    
    while (true) {
        {
            QMutexLocker locker(&m_mutex);
            if (!m_isRunning) break;
        }
        
        // 从采集线程获取帧
        cv::Mat frame;
        if (!m_captureThread->getFrame(frame)) {
            msleep(5);  // 没有新帧，短暂等待
            continue;
        }
        
        // 处理图像
        QElapsedTimer timer;
        timer.start();
        
        cv::Mat processed = processImage(frame);
        
        int elapsed = timer.elapsed();
        
        // 转换为 QImage 并发送给 UI
        QImage qImage = cvMatToQImage(processed);
        if (!qImage.isNull()) {
            emit frameProcessed(qImage, elapsed);
        }
    }
    
    qDebug() << "处理线程结束";
}
