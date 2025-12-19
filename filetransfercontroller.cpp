#include "FileTransferController.h"
#include <QMessageBox>
#include <QInputDialog>

FileTransferController::FileTransferController(FileTransferModel* model, FileTransferView* view, QObject* parent)
    : QObject(parent), model(model), view(view)
{
    connect(view, &FileTransferView::sourceFolderSelected, this, &FileTransferController::onSourceFolderSelected);
    connect(view, &FileTransferView::destinationFolderSelected, this, &FileTransferController::onDestinationFolderSelected);
    connect(view, &FileTransferView::transferIntervalChanged, this, &FileTransferController::onTransferIntervalChanged);
    connect(view, &FileTransferView::toggleAutoTransferClicked, this, &FileTransferController::onToggleAutoTransferClicked);
    connect(view, &FileTransferView::manualTransferClicked, this, &FileTransferController::onManualTransferClicked);
    connect(model, &FileTransferModel::autoTransferStatusChanged, this, &FileTransferController::onAutoTransferStatusChanged);
    connect(model, &FileTransferModel::transferCompleted, this, &FileTransferController::onTransferCompleted);

    view->setTransferInterval(model->getTransferInterval());
}

void FileTransferController::onSourceFolderSelected(const QString& folder) {
    model->setSourceFolder(folder);
    view->setSourceFolder(folder);
}

void FileTransferController::onDestinationFolderSelected(const QString& folder) {
    model->setDestinationFolder(folder);
    view->setDestinationFolder(folder);
}

void FileTransferController::onTransferIntervalChanged(double interval) {
    double newInterval = QInputDialog::getDouble(view, "更改自动传输间隔", "请输入新的自动传输间隔(秒):", interval);
    if (newInterval != interval) {
        if (newInterval > 0.0) {
            model->setTransferInterval(newInterval);
            view->setTransferInterval(newInterval);
            if (model->isAutoTransferEnabled()) {
                model->notifyIntervalChange();  // Notify the running task of the new interval
            }
        }
        else {
            QMessageBox::warning(view, "输入错误", "传输间隔必须是正数!");
        }
    }
}

void FileTransferController::onToggleAutoTransferClicked(const QString &sourceFolder, const QString &destinationFolder, double interval) {
    if (model->isAutoTransferEnabled()) {
        model->stopAutoTransfer();
    } else {
        if (model->validateDirectories(sourceFolder, destinationFolder) && interval > 0.0) {
            model->startAutoTransfer();
        }
    }
}

void FileTransferController::onManualTransferClicked(const QString& sourceFolder, const QString& destinationFolder) {
    if (model->validateDirectories(sourceFolder, destinationFolder)) {
        model->manualTransfer();
    }
}

void FileTransferController::onAutoTransferStatusChanged(bool enabled) {
    view->setAutoTransferStatus(enabled);
    view->setTransferButtonEnabled(!enabled);
}

void FileTransferController::onTransferCompleted(bool success) {
    if (success) {
        QMessageBox::information(view, "提示", "文件传输成功");
    } else {
        QMessageBox::warning(view, "错误", "文件传输失败");
    }
}
