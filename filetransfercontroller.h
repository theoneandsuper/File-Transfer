#ifndef FILETRANSFERCONTROLLER_H
#define FILETRANSFERCONTROLLER_H

#include <QObject>
#include "FileTransferModel.h"
#include "FileTransferView.h"

class FileTransferController : public QObject {
    Q_OBJECT

public:
    FileTransferController(FileTransferModel* model, FileTransferView* view, QObject* parent = nullptr);

private slots:
    void onSourceFolderSelected(const QString& folder);
    void onDestinationFolderSelected(const QString& folder);
    void onTransferIntervalChanged(double interval);
    void onToggleAutoTransferClicked(const QString &sourceFolder, const QString &destinationFolder, double interval);
    void onManualTransferClicked(const QString& sourceFolder, const QString& destinationFolder);
    void onAutoTransferStatusChanged(bool enabled);
    void onTransferCompleted(bool success);


private:
    FileTransferModel* model;
    FileTransferView* view;
};

#endif // FILETRANSFERCONTROLLER_H
