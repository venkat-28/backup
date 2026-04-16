#ifndef NUMPAD_H
#define NUMPAD_H

#include <QWidget>
#include "ciws_core.h"
#include <QList>
#include <QCheckBox>
#include <QSettings>
#include <QFile>
#include <QSet>
#include "accountpreferences.h"
#include "linphone/linphonecore.h"
#include <QPropertyAnimation>
#include <QVBoxLayout>
#include "cust_conf.h"
#include <QString>
#include <QListView>
#include <QStandardItemModel>
#include <QThread>
#include <QMutex>
#include <chrono>
#include <thread>
#include <pthread.h>
#define file_name "config.txt"

#define APP_VERSION "v2.0.0 (CR)"


using namespace std;
namespace Ui
{
    class Numpad;
}

class Numpad : public QWidget
{
    Q_OBJECT
public:
//    ms_mutex_t IPS_lock;
    explicit Numpad(QWidget *parent = 0);
    ~Numpad();
    Ui::Numpad *ui;
    vector<vector<string>> custom_conference_list;
//    ms_thread_t network_monitor;
    void updateTimer();
//    void daemon_peer_status(Numpad *args);
    void daemon_peer_status();
    void get_state(LinphoneCallState state, const char *addr, const char *message);
    void disableSelectedCheckboxes(const QList<QString> &selectedIPs);
    void enableUnSelectedCheckboxes(const QList<QString> &selectedIPs);
    void on_showCustConfDialog();
    void on_call_end(const char *addr);
    void on_call_decline(const char *addr);
    void monitor_config_file_changes(Numpad *num);
//    void update_cust_conf_list(vector<vector<string>> &current_conf_list);
    void stopThreads();
//    static void* staticThreadFunction_peer_status(void* arg) {
//            Numpad* instance = static_cast<Numpad*>(arg);
//            instance->daemon_peer_status(instance);
//            return nullptr;
//    }
    static void* staticThreadFunction_peer_status(void* arg) {
        Numpad* instance = static_cast<Numpad*>(arg);
        if (instance) {
            instance->daemon_peer_status(); // Call the non-static member function
        }
        return nullptr;
    }

//    static void* staticThreadFunction_peer_status(void* arg);
    static void* config_file_changes_thread(void *arg){
        Numpad* instance = static_cast<Numpad*>(arg);
        instance->monitor_config_file_changes(instance);
        return nullptr;
    }
private slots:
    void on_pushButton_clear_clicked();
    void on_pushButton_0_clicked();
    void on_pushButton_1_clicked();
    void on_pushButton_2_clicked();
    void on_pushButton_3_clicked();
    void on_pushButton_4_clicked();
    void on_pushButton_5_clicked();
    void on_pushButton_6_clicked();
    void on_pushButton_7_clicked();
    void on_pushButton_8_clicked();
    void on_pushButton_9_clicked();
    void on_pushButton_aster_clicked();
    void on_pushButton_sharp_clicked();
    void on_call_clicked();
    void on_hang_clicked();
    void cust_conf_click(int index, string conf_list);
    //    void on_record_clicked();
    void write_logs();
    //    void preferences_Action_Triggered(QAction *action);
    //    void prefsAccepted(QObject *);
    void setupProxyList();
    void disableButtons();
    void enableButtons();
    void on_call(const char *addr);
    //    void on_preferences_clicked();
    void on_ptt_call_clicked();
    void ptt_triggered();
    void initialise();
    bool validate(QString str);
    void append_id(QString str);
    void remove_id(QString str);
    void on_configure_clicked();
    void display_logs();
    //    bool on_record_calls_clicked();
    void on_volume_clicked();

    void append_ipcheck_id(QString str);
    bool isIPActive(const QString &ip);
    int send_udp_active();
    int send_udp_inactive();
    void increaseVolume();
    void decreaseVolume();
    void updateCheckboxName(const QString &section, const QString &newName);
    void loadCustomCheckboxNames();

public slots:
    void call_state_reciver(char *address, LinphoneCallState state, const char *message);
    void setSystemVolume(int value);

private slots :
    void toggleSlidingWindow(bool open);
    void call_on();
    void call_off();

    void on_version_info_clicked();

    void on_edit_clicked();

    void on_radioButton_clicked();

private:
    void push(int n);
    QHash<int, QString> IPs;
    QHash<QString, int> IDs;
    bool ptt_var;
    bool svol = true;
    QWidget *dimOverlay;
    QString filename;
    QList<QCheckBox *> checkBoxes;
    QPropertyAnimation *shakeAnimation1;
    QPropertyAnimation *shakeAnimation2;
    QTimer *timer = nullptr;
    bool hasIncomingCall = false;
    int elapsedTime = 0;
    QSet<QString> set;
    void in_calling_state(QString uri);
    LinphoneProxyConfig *getCurrentSelectedProxy();
    QString host;
    QString present_host;
    Core *core;
    int count = 0;
    QPushButton *call;
    bool rotated;
    bool income = false;

    void setupSlidingWindow();
    QListView *listView;
    QStandardItemModel *model;
    QFrame *slidingPanel;
    QPropertyAnimation *animation;
    bool panelVisible;
//    QStringList extractedIPs;

//    QMutex IPS_mutex;
    pthread_t peerStatusThread;
    mutex IPS_mutex;


};

#endif // NUMPAD_H
