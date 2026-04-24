#ifndef VIDEOCAPTURETHREAD_H
#define VIDEOCAPTURETHREAD_H

#include <QThread>
#include <QMutex>
#include <QWaitCondition>
#include <QStringList>
#include <QElapsedTimer>
#include <opencv2/opencv.hpp>

enum CaptureSource {
    SOURCE_CAMERA,
    SOURCE_VIDEO_FILE,
    SOURCE_IMAGE_FOLDER
};

class VideoCaptureThread : public QThread
{
	Q_OBJECT

public:
    explicit VideoCaptureThread(QObject *parent = nullptr);
    ~VideoCaptureThread();

	void startCamera(int cameraIndex = 0);// 启动摄像头
    void startVideoFile(const QString &filePath);// 启动视频文件
    void startImageFolder(const QString &folderPath, int fps = 30);
    void stopCapture();  // 停止采集
    bool isRunning();

    // 消费者（处理线程）调用此方法获取帧
    bool getFrame(cv::Mat &frame);
    int getFps();

signals:
    void fpsUpdated(int fps);// 发送实时帧率
    void sourceChanged(const QString &info);  // 发送当前源信息

protected:
    void run() override;

private:
    cv::VideoCapture m_capture;
    cv::Mat m_currentFrame;
    
    QMutex m_mutex;// 保护帧缓冲区
    QWaitCondition m_cond; // 通知消费者有新帧
    
    bool m_isRunning = false;
    bool m_newFrameAvailable = false;
    
    CaptureSource m_source = SOURCE_CAMERA;
    int m_cameraIndex = 0;
    QString m_filePath;
    QString m_folderPath;
    QStringList m_imageList;
    int m_imageFps = 30;
    int m_currentImageIndex = 0;
    bool m_isCamera = true;
    
    int m_fps = 0;
    qint64 m_frameCount = 0;
    QElapsedTimer m_fpsTimer;
    
    void loadImageFolder();
};

#endif // VIDEOCAPTURETHREAD_H
