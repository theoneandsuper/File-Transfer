#ifndef FILETRANSFERMODEL_H
#define FILETRANSFERMODEL_H

#include <QString>
#include <QObject>
#include <atomic>
#include <thread>
#include <mutex>
#include <condition_variable>

class FileTransferModel : public QObject {
    Q_OBJECT

public:
    FileTransferModel(QObject* parent = nullptr);
    ~FileTransferModel();

    void setSourceFolder(const QString& folder);
    void setDestinationFolder(const QString& folder);
    void setTransferInterval(double interval);
    double getTransferInterval() const;

    void startAutoTransfer();
    void stopAutoTransfer();
    bool isAutoTransferEnabled() const;
    void notifyIntervalChange();
    void manualTransfer();

    bool validateDirectories(const QString& sourceFolder, const QString& destinationFolder) const;

signals:
    void transferCompleted(bool success);
    void autoTransferStatusChanged(bool enabled);
    void destinationFolderChanged(const QString &folder);

private:
    QString sourceFolder;
    QString destinationFolder;
    std::atomic<double> transferInterval;
    std::atomic<bool> isAutoTransferOn;
    std::thread autoTransferThread;
    std::mutex mtx;
    std::condition_variable cv;
    std::atomic<bool> isManualTransferRunning;

    void autoTransferTask();
    void transferFiles(const std::string& mode);
};


#endif // FILETRANSFERMODEL_H
