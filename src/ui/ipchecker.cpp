#include "ipchecker.h"
#include <QDebug>

void IPChecker::checkIPs() {
    while (true) {
        {
            QMutexLocker locker(&mutex);
            if (!running) {
                return;
            }
        }

        for (const QString &sipFormat : ips) {
            QStringList parts = sipFormat.split('@');
            if (parts.size() > 1) {
                QString ipAddress = parts.last();

                emit ipChecked(ipAddress);

            }
        }

        QThread::sleep(5);
    }
}
