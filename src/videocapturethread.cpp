#include "videocapturethread.h"
#include <QDir>
#include <QDebug>

VideoCaptureThread::VideoCaptureThread(QObject *parent)
    : QThread(parent)
{
}

VideoCaptureThread::~VideoCaptureThread()
{
    stopCapture();
    wait(3000);
}


void VideoCaptureThread::startCamera(int cameraIndex)
{
    m_source = SOURCE_CAMERA;
    m_cameraIndex = cameraIndex;
    m_isRunning = true;
    start();
}

void VideoCaptureThread::startVideoFile(const QString &videoFile)
{
	m_source = SOURCE_VIDEO_FILE;
	m_filePath = videoFile;
	m_isRunning = true;
	start();
}


void VideoCaptureThread::startImageFolder(const QString &folderPath, int fps)
{
    m_source = SOURCE_IMAGE_FOLDER;
    m_folderPath = folderPath;
    m_imageFps = fps;
    loadImageFolder();
    m_isRunning = true;
    start();
}

void VideoCaptureThread::loadImageFolder()
{
    QDir dir(m_folderPath);
    QStringList filters;
    filters << "*.jpg" << "*.jpeg" << "*.png" << "*.bmp" << "*.webp";
    m_imageList = dir.entryList(filters, QDir::Files, QDir::Name);
    m_currentImageIndex = 0;
    
    qDebug() << "加载图片:" << m_imageList.size() << "张";
}

void VideoCaptureThread::stopCapture()
{
    QMutexLocker locker(&m_mutex);
    m_isRunning = false;
    m_cond.wakeAll();
}

bool VideoCaptureThread::isRunning()
{
    QMutexLocker locker(&m_mutex);
    return m_isRunning;
}

bool VideoCaptureThread::getFrame(cv::Mat &frame)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_newFrameAvailable) {
        m_cond.wait(&m_mutex, 100);
    }
    
    if (!m_newFrameAvailable || m_currentFrame.empty()) {
        return false;
    }
    
    frame = m_currentFrame.clone();
    m_newFrameAvailable = false;
    return true;
}

int VideoCaptureThread::getFps()
{
    QMutexLocker locker(&m_mutex);
    return m_fps;
}


void VideoCaptureThread::run()
{
    m_fpsTimer.start();
    int frameDelayMs = 1000 / m_imageFps;  // 图片模式用固定帧率
    
    while (true) {
        {
            QMutexLocker locker(&m_mutex);
            if (!m_isRunning) break;
        }
        
        cv::Mat frame;
        bool success = false;
        
        // ========== 根据数据源读取帧 ==========
        switch (m_source) {
            
            // ---- 摄像头模式 ----
            case SOURCE_CAMERA: {
                if (!m_capture.isOpened()) {
                    m_capture.open(m_cameraIndex);
                    m_capture.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
                    m_capture.set(cv::CAP_PROP_FRAME_HEIGHT, 720);
                    emit sourceChanged(QString("摄像头 #%1").arg(m_cameraIndex));
                }
                success = m_capture.read(frame);
                break;
            }
            
            // ---- 视频文件模式 ----
            case SOURCE_VIDEO_FILE: {
                if (!m_capture.isOpened()) {
					m_capture.open(m_filePath.toStdString());
                    double videoFps = m_capture.get(cv::CAP_PROP_FPS);
                    if (videoFps > 0) frameDelayMs = 1000 / videoFps;
                    emit sourceChanged(QString("视频: %1").arg(m_filePath));
                }
                success = m_capture.read(frame);
                
                // 视频循环播放
                if (!success) {
                    m_capture.set(cv::CAP_PROP_POS_FRAMES, 0);
                    continue;
                }
                break;
            }
            
            // ---- 图片文件夹模式 ----
            case SOURCE_IMAGE_FOLDER: {
                if (m_imageList.isEmpty()) {
                    emit sourceChanged("图片文件夹为空");
                    msleep(1000);
                    continue;
                }
                
                QString imagePath = m_folderPath + "/" + m_imageList[m_currentImageIndex];
                frame = cv::imread(imagePath.toStdString());
                success = !frame.empty();
                
                if (success) {
                    m_currentImageIndex = (m_currentImageIndex + 1) % m_imageList.size();
                    emit sourceChanged(QString("图片 %1/%2: %3")
                        .arg(m_currentImageIndex + 1) 
						.arg(m_imageList.size())
                        .arg(m_imageList[m_currentImageIndex]));
                }
                break;
            }
        }
        
        if (!success || frame.empty()) {
            msleep(10);
            continue;
        }
        // ========== 计算 FPS ==========
        m_frameCount++;
        if (m_fpsTimer.elapsed() >= 1000) {
            QMutexLocker locker(&m_mutex);
            m_fps = m_frameCount;
            m_frameCount = 0;
            m_fpsTimer.restart();
            emit fpsUpdated(m_fps);
        }
        
        // ========== 放入缓冲区 ==========
        {
            QMutexLocker locker(&m_mutex);
            m_currentFrame = frame.clone();
            m_newFrameAvailable = true;
            m_cond.wakeAll();
        }
        
        // 控制帧率
        if (m_source == SOURCE_IMAGE_FOLDER) {
            msleep(frameDelayMs);  // 图片模式固定帧率
        } else {
            msleep(5);  // 视频/摄像头模式
        }
    }
	m_capture.release();
    qDebug() << "采集线程结束";
}
