#include "FileTransferModel.h"
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QMessageBox>

FileTransferModel::FileTransferModel(QObject* parent)
    : QObject(parent), transferInterval(60.0), isAutoTransferOn(false), isManualTransferRunning(false) {}

FileTransferModel::~FileTransferModel() {
    stopAutoTransfer();
}

void FileTransferModel::setSourceFolder(const QString& folder) {
    sourceFolder = folder;
}

void FileTransferModel::setDestinationFolder(const QString& folder) {
    if (folder != destinationFolder) {
        destinationFolder = folder;
        emit destinationFolderChanged(folder);  // 发射信号
    }
}

void FileTransferModel::setTransferInterval(double interval) {
    transferInterval = interval;
}

double FileTransferModel::getTransferInterval() const {
    return transferInterval;
}

bool FileTransferModel::validateDirectories(const QString& sourceFolder, const QString& destinationFolder) const {
    if (sourceFolder.isEmpty() || destinationFolder.isEmpty()) {
        QMessageBox::warning(nullptr, "输入错误", "请同时选择源文件夹和目标文件夹");
        return false;
    }
    if (!QFileInfo::exists(sourceFolder)) {
        QMessageBox::warning(nullptr, "输入错误", "源文件夹路径不存在");
        return false;
    }
    if (sourceFolder == destinationFolder) {
        QMessageBox::warning(nullptr, "输入错误", "源文件夹和目标文件夹不能相同");
        return false;
    }
    return true;
}

void FileTransferModel::startAutoTransfer() {
    isAutoTransferOn = true;
    if (autoTransferThread.joinable()) return;

    autoTransferThread = std::thread(&FileTransferModel::autoTransferTask, this);
    emit autoTransferStatusChanged(true);
}

void FileTransferModel::stopAutoTransfer() {
    isAutoTransferOn = false;
    cv.notify_one();
    if (autoTransferThread.joinable()) {
        autoTransferThread.join();
    }
    emit autoTransferStatusChanged(false);
}

bool FileTransferModel::isAutoTransferEnabled() const {
    return isAutoTransferOn;
}

void FileTransferModel::notifyIntervalChange() {
    cv.notify_one();
}

void FileTransferModel::manualTransfer() {
    if (isManualTransferRunning) {
        return;
    }

    isManualTransferRunning = true;

    std::thread([this]() {
        this->transferFiles("manual");

        isManualTransferRunning = false;
        cv.notify_one();
    }).detach();
}

void FileTransferModel::autoTransferTask() {
    if (!isManualTransferRunning) {
        transferFiles("auto");
    }
    while (isAutoTransferOn) {
        std::unique_lock<std::mutex> lck(mtx);
        cv.wait(lck, [this]() { return !isManualTransferRunning; });
        cv.wait_for(lck, std::chrono::duration<double>(transferInterval), [this]() { return !isAutoTransferOn || isManualTransferRunning; });
        if (isAutoTransferOn && !isManualTransferRunning) {
            transferFiles("auto");
        }
    }
}


void FileTransferModel::transferFiles(const std::string& mode) {
    if (!QFileInfo::exists(destinationFolder)) {
        QDir().mkdir(destinationFolder);
    }

    QFile logFile(QDir::currentPath() + "/日志.txt");
    if (logFile.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&logFile);
        QDir sourceDir(sourceFolder);
        QStringList files = sourceDir.entryList(QDir::Files);
        foreach(QString file, files) {
            QString sourceFilePath = sourceDir.absoluteFilePath(file);
            QString destinationFilePath = destinationFolder + "/" + file;
            if (!QFile::exists(destinationFilePath)) {
                QFile::copy(sourceFilePath, destinationFilePath);
                out << QDateTime::currentDateTime().toString() << ": " << sourceFilePath << " 已传输到 " << destinationFolder << "\n";
            }
        }
        logFile.close();
        if (mode == "manual") {
            emit transferCompleted(true);
        }
    } else {
        emit transferCompleted(false);
    }
}
