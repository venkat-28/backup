#ifndef Core_H
#define Core_H
#include <QObject>
#include "proxy.h"
#include "linphone/linphonecore.h"
#include <QPropertyAnimation>
#include <vector>
#include <QProcess>
#include <QMap>
using namespace std;
static void call_state_changed(LinphoneCore *lc, LinphoneCall *call, LinphoneCallState state, const char *message);
static void qlinphone_global_state_changed(LinphoneCore *, LinphoneGlobalState, const char *msg);
static void qlinphone_auth_info_requested(LinphoneCore *lc, const char *realm, const char *username, const char *domain);
static void qlinphone_registration_state_changed(LinphoneCore *lc, LinphoneProxyConfig *cfg, LinphoneRegistrationState cstate, const char *message);

const QString config_path = "config.json";
const QString callLogsFilePath = "call_logs.txt";
const QString pttFilePath = "ptt_state.txt";
const QString configFilePath = ".acb";

class Core : public QObject
{
    Q_OBJECT
public:
    enum c_state
    {
        OUTGOING,
        CONNECTED,
        DISCONNECTED,
        RINGING,
    };
    explicit Core(QObject *parent = 0);
    ~Core();
    c_state c_currentstate;
    LinphoneCore *core() const { return lc; }
    LinphoneCall *call;
    LinphoneConference *conference;
    int get_no_calls();
    LinphoneConference *get_existing_conference();
    LinphoneCall *initiate_call(const QString &participant);
    const LinphoneConferenceParams *conference_params;
    class ui_outgoing *out_going;
    QString recordFilePath_incoming;
    QString recordFilePath_outgoing;
    QString recordFilePath_conference;
    QHash<QString, int> IDs;
    const MSMediaStreamSessions *ms_sessions;

    QString pipePath;
    QString recorderIp;
    QString recorderPort;
    bool pipeRecordEnabled = false;
    QProcess *forwarderProcess;

    // ─────────────────────────────────────────────────────────────────────
    // FIX: Conference participant tracking
    // Maps LinphoneCall pointer to the participant's SIP address
    // This allows us to recover the actual caller in conference scenarios
    // ─────────────────────────────────────────────────────────────────────
    QMap<LinphoneCall*, QString> callParticipantMap;

    void startForwarder();
    void stopForwarder();
    void reloadRecorderConfig();   // ← FIX 1: re-reads pipe_path/recorder_ip/recorder_port from JSON

    const QList<LinphoneProxyConfig *> &accounts() const { return proxies; }
    LinphoneProxyConfig *createNewProxy() const;
    void record(LinphoneCore *lc, LinphoneCall *call);
    void addProxy(LinphoneProxyConfig *cfg);
    void removeProxy(LinphoneProxyConfig *cfg);
    void read_buddy_list_conf(QHash<QString, int> &contact_list,QHash<int, QString> &IPs, vector<vector<string>> &custom_conference_list);
    void read_buddy_list(QHash<QString, int> &contact_list);
    void read_ips(QHash<int, QString> &contact_list);

    bool makeCall(const QString uri);
    bool accept_call();
    bool reject_call(LinphoneCore *lc, LinphoneCall *call);
    bool creat_conference(vector<string> conference_list);
    bool is_in_conference();
    void printSipAddress(void *data, void *user_data);
    bool terminate_call();
    bool terminate_incoming();
    bool terminate_conference();
    void remove_window();
    bool check_final_call();
    bool addConference();
    bool change_record(bool res);
    void update_changes();
    bool resumeCalls();
    void logprintf();
    QSet<QString> isSipAddressInCall();
    bool record_var = false;
    QList<QString> last_call_log_fetch();
    int writeContentToFile(const QString &filePath, const QString &content);
    const char *core_config_pth = "linphone";
    const QString core_config_content =
        "[net]\n"
        "nat_policy_ref=CuTy50ZPg1gcTPE\n"
        "mtu=1300\n\n"

        "[nat_policy_0]\n"
        "ref=CuTy50ZPg1gcTPE\n\n"

        "[sip]\n"
        "root_ca=/usr/share/linphone/rootca.pem\n"
        "verify_server_certs=1\n"
        "verify_server_cn=1\n"
        "contact=sip:user@unknown-host\n"
        "media_encryption=none\n"
        "default_proxy=-1\n"
        "guess_hostname=1\n"
        "inc_timeout=30\n"
        "in_call_timeout=0\n"
        "delayed_timeout=4\n"
        "register_only_when_network_is_up=1\n"
        "register_only_when_upnp_is_ok=1\n\n"

        "[app]\n"
        "auto_download_incoming_files_max_size=-1\n"
        "sender_name_hidden_in_forward_message=0\n\n"

        "[misc]\n"
        "uuid=f20b3f22-5c2a-00f7-b752-1303d6badc8c\n\n"

        "[audio_codec_0]\n"
        "mime=PCMU\n"
        "rate=8000\n"
        "channels=1\n"
        "enabled=0\n\n"

        "[rtp]\n"
        "audio_rtp_port=7078\n"
        "video_rtp_port=9078\n"
        "text_rtp_port=11078\n"
        "audio_jitt_comp=2147483647\n"
        "video_jitt_comp=60\n"
        "nortp_timeout=15\n"
        "audio_adaptive_jitt_comp_enabled=1\n"
        "video_adaptive_jitt_comp_enabled=1\n\n"

        "[sound]\n"
        "remote_ring=/usr/share/sounds/linphone/ringback.wav\n"
        "playback_gain_db=0.000000\n"
        "mic_gain_db=0.000000\n\n";
    const QString ciws_acb_default_content =
        "{\n"
        "    \"contacts\": [\n"
        "        {\n"
        "        \"name\":\"ccu\",\n"
        "        \"address\": \"sip:user@10.10.10.100\",\n"
        "        \"index\": 0\n"
        "        },\n"
        "        {\n"
        "        \"name\":\"sr\",\n"
        "        \"address\": \"sip:user@10.10.10.200\",\n"
        "        \"index\": 1\n"
        "        },\n"
        "        {\n"
        "        \"name\":\"fcr1\",\n"
        "        \"address\": \"sip:user@10.10.20.100\",\n"
        "        \"index\": 2\n"
        "        },\n"
        "        {\n"
        "        \"name\":\"fcr2\",\n"
        "        \"address\": \"sip:user@10.10.30.100\",\n"
        "        \"index\": 3\n"
        "        },\n"
        "        {\n"
        "        \"name\":\"gun1\",\n"
        "        \"address\": \"sip:user@10.10.40.100\",\n"
        "        \"index\": 4\n"
        "        },\n"
        "        {\n"
        "        \"name\":\"gun2\",\n"
        "        \"address\": \"sip:user@10.10.50.100\",\n"
        "        \"index\": 5\n"
        "        },\n"
        "        {\n"
        "        \"name\":\"gun3\",\n"
        "        \"address\": \"sip:user@10.10.60.100\",\n"
        "        \"index\": 6\n"
        "        },\n"
        "        {\n"
        "        \"name\":\"gun4\",\n"
        "        \"address\": \"sip:user@10.10.70.100\",\n"
        "        \"index\": 7\n"
        "        }\n"
        "    ],\n"
        "    \"default_host\": {\n"
        "        \"host\": \"sip:user@10.\",\n"
        "        \"host_server\": \"sip:10.10.\",\n"
        "        \"present_host\": \"sip:user@10.10.\"\n"
        "    },\n"
        "    \"current_user\": {\n"
        "        \"identity\": \"sip:user@10.10.10.100\",\n"
        "        \"sip_address\": \"sip:10.10.10.100 \"\n"
        "    },\n"
        "    \"password\":\"1234\"\n"
        "}\n";

signals:
    void callStateChanged(LinphoneCall *call, LinphoneCallState state, const QString &message);
    void registrationStateChanged(QLProxy cfg, LinphoneRegistrationState state);
    void call_state_emitter(char *address, LinphoneCallState state, const char *message);
public slots:
private slots:
    void iterate();

private:
    LinphoneCore *lc;
    QList<LinphoneProxyConfig *> proxies;
    void onRegistrationStateChanged(LinphoneProxyConfig *cfg, LinphoneRegistrationState state);

    friend void call_state_changed(LinphoneCore *lc, LinphoneCall *call, LinphoneCallState cstate, const char *message);
    friend void qlinphone_global_state_changed(LinphoneCore *, LinphoneGlobalState, const char *msg);
    friend void qlinphone_registration_state_changed(LinphoneCore *lc, LinphoneProxyConfig *cfg, LinphoneRegistrationState cstate, const char *message);
};

#endif // Core_H