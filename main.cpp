#include <QApplication>
#include "FileTransferModel.h"
#include "FileTransferView.h"
#include "FileTransferController.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    FileTransferModel model;
    FileTransferView view;
    FileTransferController controller(&model, &view);

    view.show();
    return app.exec();
}
