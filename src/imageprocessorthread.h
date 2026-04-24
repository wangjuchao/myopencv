#ifndef IMAGEPROCESSORTHREAD_H
#define IMAGEPROCESSORTHREAD_H

#include <QThread>
#include <QMutex>
#include <opencv2/opencv.hpp>
#include "videocapturethread.h"

// 处理算法枚举
enum ProcessMode {
    MODE_NONE = 0,           // 原图
    MODE_GRAY,               // 灰度化
    MODE_BLUR,               // 高斯模糊
    MODE_EDGE,               // 边缘检测
    MODE_BINARY,             // 二值化
    MODE_SHARPEN,            // 锐化
    MODE_MOSAIC,             // 马赛克
    MODE_FACE_DETECTION      // 人脸检测（需要额外配置）
};

class ImageProcessorThread : public QThread
{
    Q_OBJECT

public:
    explicit ImageProcessorThread(VideoCaptureThread *captureThread, QObject *parent = nullptr);
    ~ImageProcessorThread();

    void setProcessMode(ProcessMode mode);
    void setParam(int param);              // 通用参数（如阈值、强度等）
    void stopProcessing();

signals:
    void frameProcessed(const QImage &image, int processTimeMs);  // 处理完成，发送给 UI

protected:
    void run() override;

private:
    VideoCaptureThread *m_captureThread;
    ProcessMode m_mode = MODE_NONE;
    int m_param = 128;                     // 默认参数
    
    QMutex m_mutex;
    bool m_isRunning = false;
    
    cv::Mat processImage(const cv::Mat &src);  // 图像处理算法
    QImage cvMatToQImage(const cv::Mat &mat);  // 转换函数
};

#endif // IMAGEPROCESSORTHREAD_H
