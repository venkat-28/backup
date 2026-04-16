#include <QDebug>
#include <QStandardPaths>
#include <QDir>
#include <QInputDialog>
#include <QTimer>
#include <QThread>
#include "ciws_core.h"
#include "linphone/linphonecore.h"
#include <QtWidgets>
#include "bctoolbox/list.h"
#include "numpad.h"
#include <QList>
#include <limits>
#include "cust_conf.h"
#include <fstream>
//#include "jsoncpp/json/json.h"
#include <json/json.h>
#include <string.h>
#include <belle-sip/object.h>

using namespace std;

// ---------------------------------------------------------------------------
// Helper: are we currently in a conference?
// ---------------------------------------------------------------------------
static bool isConferenceCall(LinphoneCore *lc)
{
    return linphone_core_is_in_conference(lc) &&
           (linphone_core_get_conference(lc) != nullptr);
}

// ---------------------------------------------------------------------------
// record() — called at LinphoneCallStreamsRunning ONLY
//   Decides whether this is a plain call or a conference leg and
//   calls the correct recording API.
// ---------------------------------------------------------------------------
/*
static void record(LinphoneCore *lc, LinphoneCall *call)
{
    LinphoneConference *conf = linphone_core_get_conference(lc);
    if (isConferenceCall(lc)) {
        // ── Conference path ──────────────────────────────────────────────
        // linphone_core_set_record_file() was already called in creat_conference()
        // or accept_call()/makeCall() before the call was made.
        // Now we just need to actually start conference recording.
        qDebug() << "[RECORD] Conference detected — calling linphone_conference_start_recording()";
        int ret = linphone_conference_start_recording(conf,
                          linphone_core_get_record_file(lc));
        if (ret != 0) {
            qDebug() << "[RECORD] linphone_conference_start_recording() failed, ret=" << ret;
        } else {
            qDebug() << "[RECORD] Conference recording started on file:"
                     << linphone_core_get_record_file(lc);
        }
    } else {
        // ── Single call path ─────────────────────────────────────────────
        // linphone_call_params_set_record_file() was already set in
        // makeCall() / accept_call() via call params.
        // Streams are now live — safe to start recording.
        qDebug() << "[RECORD] Single call — calling linphone_call_start_recording()";
        linphone_call_start_recording(call);
        int isRec = linphone_call_is_recording(call);
        qDebug() << "[RECORD] linphone_call_is_recording()=" << isRec;
        if (!isRec) {
            qDebug() << "[RECORD] WARNING: recording did not start — check pipe open state";
        }
    }
}
*/
static void record(LinphoneCore *lc, LinphoneCall *call)
{
    LinphoneConference *conf = linphone_core_get_conference(lc);
    if (isConferenceCall(lc)) {
        if (!conf) {
            qDebug() << "[RECORD] conf is NULL, skipping";
            return;
        }
        if (linphone_conference_is_recording(conf)) {
            qDebug() << "[RECORD] Already recording, skipping";
            return;
        }
        Core *c = (Core *)linphone_core_get_user_data(lc);
        std::string pipePathStd = c->pipePath.toStdString(); // ← named variable, stays alive
        const char *path = pipePathStd.c_str();              // ← valid pointer
        if (!path || strlen(path) == 0) {
            qDebug() << "[RECORD] pipePath empty, skipping";
            return;
        }
        qDebug() << "[RECORD] Conference start recording, path=" << path;
        int ret = linphone_conference_start_recording(conf, path);
        if (ret != 0)
            qDebug() << "[RECORD] start_recording failed ret=" << ret << "— will retry on next StreamsRunning";
        else
            qDebug() << "[RECORD] Conference recording started on:" << path;
    }else {
        qDebug() << "[RECORD] Single call — calling linphone_call_start_recording()";
        linphone_call_start_recording(call);
        int isRec = linphone_call_is_recording(call);
        qDebug() << "[RECORD] linphone_call_is_recording()=" << isRec;
        if (!isRec) {
            qDebug() << "[RECORD] WARNING: recording did not start";
        }
    }
}

// ---------------------------------------------------------------------------
// call_state_changed callback
// ---------------------------------------------------------------------------
void call_state_changed(LinphoneCore *lc, LinphoneCall *call,
                        LinphoneCallState state, const char *message)
{
    Core *c = (Core *)linphone_core_get_user_data(lc);

    if (call == NULL) {
        qDebug() << "Call is NULL in call_state_changed";
        return;
    }

    // ─────────────────────────────────────────────────────────────────────
    // FIX: Track the actual participant address for conference calls
    // When we first encounter a call, store its remote address.
    // For conference scenarios, this preserves the participant's real address
    // before Linphone might return the conference focus URI instead.
    // ─────────────────────────────────────────────────────────────────────
    if (state == LinphoneCallIncomingReceived || state == LinphoneCallOutgoingInit) {
        const LinphoneAddress *remote_address = linphone_call_get_remote_address(call);
        if (remote_address != NULL) {
            char *remote_user = linphone_address_as_string(remote_address);
            if (remote_user != NULL) {
                c->callParticipantMap[call] = QString(remote_user);
                qDebug() << "[PARTICIPANT_MAP] Stored participant:" << remote_user;
                ms_free(remote_user);
            }
        }
    }

    // ─────────────────────────────────────────────────────────────────────
    // FIX: Use tracked participant address if available
    // For conference calls, this ensures we emit the actual participant,
    // not the conference focus URI.
    // ─────────────────────────────────────────────────────────────────────
    QString remoteUser;
    if (c->callParticipantMap.contains(call)) {
        remoteUser = c->callParticipantMap[call];
        qDebug() << "[PARTICIPANT_MAP] Using tracked address:" << remoteUser;
    } else {
        const LinphoneAddress *remote_address = linphone_call_get_remote_address(call);
        if (remote_address == NULL) {
            qDebug() << "Failed to get remote address";
            return;
        }
        char *remote_user = linphone_address_as_string(remote_address);
        if (remote_user == NULL) {
            qDebug() << "Failed to convert remote address to string";
            return;
        }
        remoteUser = QString(remote_user);
        qDebug() << "[PARTICIPANT_MAP] No tracked address, using live address:" << remoteUser;
        ms_free(remote_user);
    }

    // Emit with the correct (possibly tracked) participant address
    c->call_state_emitter((char*)remoteUser.toStdString().c_str(), state, message);
    qDebug() << "State changed to:" << state << "Message:" << (message ? message : "");

    switch (state)
    {
    case LinphoneCallOutgoingInit:
        qDebug() << "Outgoing Init";
        break;

    case LinphoneCallOutgoingProgress:
        qDebug() << "Outgoing Progress";
        break;

    case LinphoneCallOutgoingRinging:
        qDebug() << "Outgoing Ringing";
        break;

    case LinphoneCallOutgoingEarlyMedia:
        qDebug() << "Outgoing Early Media";
        break;

    case LinphoneCallConnected:
        // ── DO NOT start recording here ──────────────────────────────────
        // Media pipeline (MSPipeSink filter) is NOT built yet at Connected.
        // linphone_call_start_recording() will return 0 (not recording) here.
        // Wait for LinphoneCallStreamsRunning below.
        qDebug() << "Connected — waiting for StreamsRunning before starting recording";
        break;
    case LinphoneCallStreamsRunning:
        qDebug() << "Call streams running — starting recording";
        if (c->pipeRecordEnabled) {
            record(lc, call);   // pipe already open due to O_RDWR, safe to call immediately
        }
        break;

    case LinphoneCallIncomingReceived:
        qDebug() << "Incoming Received";
        break;

    case LinphoneCallEnd:
        qDebug() << "Call ended.";
        // Stop forwarder only when ALL calls are gone
        if (c->pipeRecordEnabled && linphone_core_get_calls_nb(lc) == 0) {
            // Stop conference recording if we were in one
            LinphoneConference *endConf = linphone_core_get_conference(lc);

            if (isConferenceCall(lc)) {

                qDebug() << "[RECORD] Stopping conference recording";
                    linphone_conference_stop_recording(endConf);

            }
            c->stopForwarder();
        }
        // Clean up the participant map entry
        c->callParticipantMap.remove(call);
        break;

    case LinphoneCallError:
        qDebug() << "Call error:" << (message ? message : "Unknown error");
        if (c->pipeRecordEnabled && linphone_core_get_calls_nb(lc) == 0) {
            c->stopForwarder();
        }
        // Clean up the participant map entry
        c->callParticipantMap.remove(call);
        break;

    case LinphoneCallReleased:
        c->logprintf();
        qDebug() << "Call released.";
        if (c->pipeRecordEnabled && linphone_core_get_calls_nb(lc) == 0) {
            c->stopForwarder();
        }
        // Clean up the participant map entry
        c->callParticipantMap.remove(call);
        break;

    default:
        qDebug() << "Unhandled Call State:" << state;
        break;
    }
}

// ---------------------------------------------------------------------------
// Static linphone callbacks
// ---------------------------------------------------------------------------
static void qlinphone_global_state_changed(LinphoneCore *, LinphoneGlobalState,
                                           const char *msg)
{
    qDebug() << "Global state changed:" << msg;
}

static void qlinphone_auth_info_requested(LinphoneCore *lc, const char *realm,
                                          const char *username, const char *domain)
{
    QString message = "Please enter password for user " +
                      QString(username) + "@" + QString(domain);
    bool ok;
    Core *c = (Core *)linphone_core_get_user_data(lc);
    QString password = QInputDialog::getText(NULL, "Authentication required",
                                             message, QLineEdit::Password, "", &ok);
    if (ok && !password.isEmpty()) {
        auto cstringArray = password.toUtf8();
        LinphoneAuthInfo *info = linphone_auth_info_new(username, NULL,
                                     cstringArray.data(), NULL, realm, domain);
        linphone_core_add_auth_info(lc, info);
    }
}

static void qlinphone_registration_state_changed(LinphoneCore *lc,
                                                  LinphoneProxyConfig *cfg,
                                                  LinphoneRegistrationState cstate,
                                                  const char *message)
{
    qDebug() << "Registration state changed:" << message;
    Core *c = (Core *)linphone_core_get_user_data(lc);
    c->onRegistrationStateChanged(cfg, cstate);
}

// ---------------------------------------------------------------------------
// Core constructor
// ---------------------------------------------------------------------------
Core::Core(QObject *parent) : QObject(parent)
{
    forwarderProcess = nullptr;

    if (QFile::exists(configFilePath))
        qDebug() << "File exists:" << configFilePath;
    else
        qDebug() << "Creating default core config:" << writeContentToFile(configFilePath, core_config_content);

    if (QFile::exists(pttFilePath))
        qDebug() << "File exists:" << pttFilePath;
    else
        qDebug() << "Creating PTT state file:" << writeContentToFile(pttFilePath, "0");

    if (QFile::exists(callLogsFilePath))
        qDebug() << "File exists:" << callLogsFilePath;
    else
        qDebug() << "Creating call log file:" << writeContentToFile(callLogsFilePath, "");

    if (QFile::exists(config_path))
        qDebug() << "File exists:" << config_path;
    else
        qDebug() << "Creating config file:" << writeContentToFile(config_path, ciws_acb_default_content);

    static LinphoneCoreVTable vtable = {0};
    vtable.global_state_changed      = qlinphone_global_state_changed;
    vtable.auth_info_requested        = qlinphone_auth_info_requested;
    vtable.registration_state_changed = qlinphone_registration_state_changed;
    vtable.call_state_changed         = call_state_changed;

    lc = linphone_core_new(&vtable, configFilePath.toStdString().c_str(), NULL, this);
    linphone_core_clear_proxy_config(lc);

    // ── Parse config JSON ────────────────────────────────────────────────
    QFile configFile(config_path);
    if (!configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Failed to open the linphone.json file!";
        return;
    }
    QString fileContent = configFile.readAll();
    configFile.close();

    Json::Value configData;
    Json::CharReaderBuilder readerBuilder;
    string errs;
    istringstream jsonStream(fileContent.toStdString());
    if (!Json::parseFromStream(readerBuilder, jsonStream, &configData, &errs)) {
        qDebug() << "Failed to parse JSON:" << QString::fromStdString(errs);
        return;
    }
    qDebug() << "Successfully parsed JSON file!";

    pipePath    = QString::fromStdString(configData["pipe_path"].asString());
    recorderIp  = QString::fromStdString(configData["recorder_ip"].asString());
    recorderPort= QString::fromStdString(configData["recorder_port"].asString());

    qDebug() << "Pipe Path:"    << pipePath;
    qDebug() << "Recorder IP:"  << recorderIp;
    qDebug() << "Recorder Port:"<< recorderPort;

    // ── SIP proxy config ─────────────────────────────────────────────────
    const Json::Value user_config = configData["current_user"];
    string identity    = user_config["identity"].asString();
    string sip_address = user_config["sip_address"].asString();

    LinphoneProxyConfig *cfg = linphone_core_create_proxy_config(lc);
    linphone_proxy_config_edit(cfg);
    LinphoneAddress *adr = linphone_address_new(identity.c_str());
    linphone_proxy_config_set_server_addr(cfg, sip_address.c_str());
    linphone_proxy_config_set_identity_address(cfg, adr);
    linphone_core_add_proxy_config(lc, cfg);
    linphone_core_set_default_proxy_config(lc, cfg);
    linphone_proxy_config_done(cfg);

    linphone_core_set_nortp_timeout(lc, 120);
    qDebug() << "No RTP timeout set to:" << linphone_core_get_nortp_timeout(lc);

    cout << "identity:"    << identity    << endl;
    cout << "sip_address:" << sip_address << endl;

    read_buddy_list(IDs);

    const MSList *proxyList = linphone_core_get_proxy_config_list(lc);
    const MSList *proxy = proxyList;
    while (proxy) {
        proxies.append((LinphoneProxyConfig *)proxy->data);
        proxy = proxy->next;
    }

    // ── Audio settings ───────────────────────────────────────────────────
    qDebug() << "Setting audio jitter buffer";
    linphone_core_set_audio_jittcomp(lc, std::numeric_limits<int>::max());
    qDebug() << "Audio jitter buffer:" << linphone_core_get_audio_jittcomp(lc);
    qDebug() << "AVPF mode:"           << linphone_core_get_avpf_mode(lc);
    qDebug() << "Capture device:"      << linphone_core_get_capture_device(lc);
    qDebug() << "Adaptive jitter:"     << linphone_core_audio_adaptive_jittcomp_enabled(lc);

    // Enable only PCMU
    const MSList *audio_codecs = linphone_core_get_audio_codecs(lc);
    for (const MSList *elem = audio_codecs; elem != NULL; elem = elem->next) {
        OrtpPayloadType *pt = (OrtpPayloadType *)elem->data;
        if (strcmp(pt->mime_type, "PCMU") == 0) {
            linphone_core_enable_payload_type(lc, pt, TRUE);
            cout << "Enabled codec: " << pt->mime_type << endl;
        } else {
            linphone_core_enable_payload_type(lc, pt, FALSE);
            cout << "Disabled codec: " << pt->mime_type << endl;
        }
    }

    qDebug() << "Conference server enabled:" << linphone_core_conference_server_enabled(lc);

    QTimer *timer = new QTimer();
    connect(timer, &QTimer::timeout, this, &Core::iterate);
    timer->start(20);
}

// ---------------------------------------------------------------------------
// Core destructor
// ---------------------------------------------------------------------------
Core::~Core()
{
    if (lc) {
        linphone_core_destroy(lc);
        lc = NULL;
    }
    callParticipantMap.clear();
}

// ---------------------------------------------------------------------------
// startForwarder — starts the forwarder process, waits for it to open
//                  the read-end of the pipe before returning
// ---------------------------------------------------------------------------
void Core::startForwarder() {
    if (forwarderProcess && forwarderProcess->state() == QProcess::Running) {
        qDebug() << "[FORWARDER] Already running.";
        return;
    }

    // FIX 1: Always reload from JSON before building arguments so that any
    // IP/port changes saved by record_settings are picked up immediately.
    reloadRecorderConfig();

    if (!forwarderProcess) {
        forwarderProcess = new QProcess(this);
        connect(forwarderProcess,
                QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                this, [this](int exitCode, QProcess::ExitStatus exitStatus) {
            qDebug() << "[FORWARDER] Finished. exit code:" << exitCode
                     << "status:" << exitStatus;
            forwarderProcess->deleteLater();
            forwarderProcess = nullptr;
        });
    }

    QString program = "./forwarder";
    QStringList arguments;
    arguments << pipePath << recorderIp << recorderPort;

    qDebug() << "[FORWARDER] Starting with arguments:" << arguments;
    forwarderProcess->start(program, arguments);

    // NO waitForStarted() — NO msleep() — returns immediately
    // O_RDWR in MSPipeSink means pipe opens without needing reader
    // Forwarder will be ready within 2-3 seconds, audio flows from that point
    qDebug() << "[FORWARDER] Process launch requested. Returning immediately.";
}
// ---------------------------------------------------------------------------
// stopForwarder
// ---------------------------------------------------------------------------
void Core::stopForwarder()
{
    if (!forwarderProcess) {
        qDebug() << "[FORWARDER] No process to stop.";
        return;
    }

    if (forwarderProcess->state() == QProcess::Running) {
        qDebug() << "[FORWARDER] Terminating...";
        forwarderProcess->terminate();
        if (!forwarderProcess->waitForFinished(3000)) {
            qWarning() << "[FORWARDER] Did not terminate gracefully, killing...";
            forwarderProcess->kill();
            forwarderProcess->waitForFinished(1000);
        }
    } else {
        qDebug() << "[FORWARDER] Process not running.";
    }

    forwarderProcess->deleteLater();
    forwarderProcess = nullptr;
    qDebug() << "[FORWARDER] Stopped and cleaned up.";
}

// ---------------------------------------------------------------------------
// reloadRecorderConfig — re-reads pipe_path, recorder_ip, recorder_port
//   from config.json so that startForwarder() always uses the latest values
//   saved by record_settings dialog.
// ---------------------------------------------------------------------------
void Core::reloadRecorderConfig()
{
    QFile configFile(config_path);
    if (!configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "[FORWARDER] reloadRecorderConfig: failed to open config";
        return;
    }
    QString fileContent = configFile.readAll();
    configFile.close();

    Json::Value configData;
    Json::CharReaderBuilder readerBuilder;
    std::string errs;
    std::istringstream jsonStream(fileContent.toStdString());
    if (!Json::parseFromStream(readerBuilder, jsonStream, &configData, &errs)) {
        qDebug() << "[FORWARDER] reloadRecorderConfig: JSON parse failed:"
                 << QString::fromStdString(errs);
        return;
    }

    pipePath     = QString::fromStdString(configData["pipe_path"].asString());
    recorderIp   = QString::fromStdString(configData["recorder_ip"].asString());
    recorderPort = QString::fromStdString(configData["recorder_port"].asString());

    qDebug() << "[FORWARDER] Reloaded config — pipePath:" << pipePath
             << " recorderIp:" << recorderIp
             << " recorderPort:" << recorderPort;
}

// ---------------------------------------------------------------------------
// makeCall — outgoing single call
// ---------------------------------------------------------------------------
bool Core::makeCall(const QString uri)
{
    if (!linphone_address_new(uri.toStdString().c_str())) {
        qDebug() << "[makeCall] Invalid URI:" << uri;
        return false;
    }

    QDateTime currentDateTime = QDateTime::currentDateTime();
    LinphoneCallParams *params = linphone_core_create_call_params(lc, NULL);

    if (pipeRecordEnabled) {
        // ── Pipe record path ─────────────────────────────────────────────
        // 1. Start forwarder FIRST so it opens read-end of pipe
        // 2. Wait for forwarder to be ready (done inside startForwarder)
        // 3. Then set record file so MSPipeSink opens write-end successfully
        startForwarder();
        linphone_call_params_set_record_file(params, pipePath.toStdString().c_str());
        qDebug() << "[makeCall] PIPE RECORD PATH:" << pipePath;

    } else if (record_var) {
        // ── WAV file record path ─────────────────────────────────────────
        const char *temp = "/home/user/Pictures/src/recordings/outgoing/";
        char *record_path = new char[strlen(temp) +
                                     currentDateTime.toString("yyyy-MM-dd-HH:mm:ss").length() + 15];
        strcpy(record_path, temp);
        strcat(record_path, ("ID:" + QString::number(IDs[uri])).toUtf8());
        strcat(record_path, "-");
        strcat(record_path, currentDateTime.toString("yyyy-MM-dd-HH:mm:ss").toStdString().c_str());
        strcat(record_path, ".wav");
        qDebug() << "[makeCall] WAV RECORD PATH:" << record_path;

        QFile file(record_path);
        if (!file.exists()) {
            if (file.open(QIODevice::WriteOnly))
                file.close();
            else
                qDebug() << "[makeCall] Failed to create WAV file.";
        }
        linphone_call_params_set_record_file(params, record_path);
        delete[] record_path;
    }

    linphone_call_params_enable_video(params, false);
    LinphoneCall *current_call = linphone_core_invite_with_params(
                                     lc, uri.toStdString().c_str(), params);
    linphone_call_params_unref(params);

    if (current_call == NULL) {
        qDebug() << "[makeCall] Could not initiate call to" << uri;
        if (pipeRecordEnabled) stopForwarder();
        return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
// accept_call — incoming single call
// ---------------------------------------------------------------------------
bool Core::accept_call()
{
    QDateTime currentDateTime = QDateTime::currentDateTime();
    LinphoneCall *call = linphone_core_get_current_call(lc);
    if (!call) {
        qDebug() << "[accept_call] No current call.";
        return false;
    }

    const LinphoneAddress *address = linphone_call_get_remote_address(call);
    const char *username = linphone_address_as_string(address);

    LinphoneCallParams *params = linphone_core_create_call_params(lc, call);

    if (pipeRecordEnabled) {
        // Same order: forwarder first, then set record file
        startForwarder();
        linphone_call_params_set_record_file(params, pipePath.toStdString().c_str());
        qDebug() << "[accept_call] INCOMING PIPE RECORD PATH:" << pipePath;

    } else if (record_var) {
        const char *temp = "/home/user/Pictures/src/recordings/incoming/";
        char *record_path = new char[strlen(temp) +
                                     currentDateTime.toString("yyyy-MM-dd-HH:mm:ss").length() + 15];
        strcpy(record_path, temp);
        strcat(record_path, ("ID:" + QString::number(IDs[username])).toUtf8());
        strcat(record_path, "-");
        strcat(record_path, currentDateTime.toString("yyyy-MM-dd-HH:mm:ss").toStdString().c_str());
        strcat(record_path, ".wav");
        qDebug() << "[accept_call] INCOMING WAV RECORD PATH:" << record_path;

        QFile file(record_path);
        if (!file.exists()) {
            if (file.open(QIODevice::WriteOnly))
                file.close();
            else
                qDebug() << "[accept_call] Failed to create WAV file.";
        }
        linphone_call_params_set_record_file(params, record_path);
        delete[] record_path;
    }

    linphone_call_params_enable_video(params, false);
    int ret = linphone_core_accept_call_with_params(lc, call, params);
    linphone_call_params_unref(params);
    return (ret == 0);
}

// ---------------------------------------------------------------------------
// creat_conference — outgoing conference
// ---------------------------------------------------------------------------
bool Core::creat_conference(vector<string> conference_list)
{
    if (pipeRecordEnabled) {
        startForwarder();
        // DO NOT call linphone_core_set_record_file() here.
        // It bleeds into individual call audio stream initialization
        // and causes the second participant to never connect + crash.
        // Conference recording is started via linphone_conference_start_recording()
        // at LinphoneCallStreamsRunning using pipePath directly.
        qDebug() << "[creat_conference] Forwarder started. Recording will begin at StreamsRunning.";
    }

    if (get_existing_conference() != nullptr) {
        qWarning() << "[creat_conference] Conference already exists.";
        return false;
    }
    if (conference_list.empty()) {
        qWarning() << "[creat_conference] No addresses provided.";
        return false;
    }

    MSList *addressList = nullptr;
    for (auto &i : conference_list) {
        LinphoneAddress *addr = linphone_address_new(i.c_str());
        if (addr)
            addressList = ms_list_append(addressList, addr);
        else
            cout << "Failed to create address: " << i << endl;
    }

    if (!addressList) {
        qWarning() << "[creat_conference] No valid addresses.";
        return false;
    }

    linphone_core_enable_conference_server(lc, true);
    qDebug() << "[creat_conference] Conference server enabled:"
             << linphone_core_conference_server_enabled(lc);

    LinphoneConferenceParams *conference_params = linphone_core_create_conference_params(lc);
    if (!conference_params) {
        qWarning() << "[creat_conference] Failed to create conference params.";
        ms_list_free_with_data(addressList, (void (*)(void *))linphone_address_unref);
        return false;
    }

    LinphoneConference *conference = linphone_core_create_conference_with_params(lc, conference_params);
    if (!conference) {
        qWarning() << "[creat_conference] Failed to create conference.";
        linphone_conference_params_unref(conference_params);
        ms_list_free_with_data(addressList, (void (*)(void *))linphone_address_unref);
        return false;
    }

    LinphoneCallParams *call_params = linphone_core_create_call_params(lc, nullptr);
    if (!call_params) {
        qWarning() << "[creat_conference] Failed to create call params.";
        linphone_conference_unref(conference);
        linphone_conference_params_unref(conference_params);
        ms_list_free_with_data(addressList, (void (*)(void *))linphone_address_unref);
        return false;
    }

    linphone_call_params_enable_audio(call_params, true);
    linphone_call_params_enable_video(call_params, false);

    if (linphone_conference_invite_participants(conference, addressList, call_params) != 0) {
        qWarning() << "[creat_conference] Failed to invite participants.";
        linphone_call_params_unref(call_params);
        linphone_conference_unref(conference);
        linphone_conference_params_unref(conference_params);
        ms_list_free_with_data(addressList, (void (*)(void *))linphone_address_unref);
        return false;
    }

    linphone_call_params_unref(call_params);
    linphone_conference_params_unref(conference_params);
    ms_list_free_with_data(addressList, (void (*)(void *))linphone_address_unref);

    qDebug() << "[creat_conference] Conference created successfully.";
    return true;
}

// ---------------------------------------------------------------------------
// terminate_conference
// ---------------------------------------------------------------------------
bool Core::terminate_conference()
{
    if (pipeRecordEnabled) {
        LinphoneConference *confToStop = linphone_core_get_conference(lc);
        if (isConferenceCall(lc)) {
            qDebug() << "[terminate_conference] Stopping conference recording";
                linphone_conference_stop_recording(confToStop);
        }
        stopForwarder();
    }

    if (linphone_core_is_in_conference(lc)) {
        linphone_core_leave_conference(lc);
        int result = linphone_core_get_calls_nb(lc);
        qDebug() << "[terminate_conference] Remaining calls:" << result;
        if (result != 0) {
            linphone_core_terminate_all_calls(lc);
            qDebug() << "[terminate_conference] Conference terminated.";
            return true;
        } else {
            qWarning() << "[terminate_conference] No calls to terminate.";
            return false;
        }
    }

    qDebug() << "[terminate_conference] Not in a conference.";
    return false;
}

// ---------------------------------------------------------------------------
// terminate_call
// ---------------------------------------------------------------------------
/*
bool Core::terminate_call()
{
    const bctbx_list_t *calls = linphone_core_get_calls(lc);
    for (const bctbx_list_t *node = calls; node != NULL; node = node->next) {
        LinphoneCall *call = (LinphoneCall *)node->data;
        LinphoneCallState state = linphone_call_get_state(call);
        if (state == LinphoneCallOutgoingProgress ||
            state == LinphoneCallStreamsRunning    ||
            state == LinphoneCallOutgoingRinging) {
            linphone_core_terminate_call(lc, call);
        } else if (state == LinphoneCallIncomingReceived) {
            return (linphone_core_decline_call(lc, call, LinphoneReasonBusy) == 0);
        }
    }
    return true;
}
*/

bool Core::terminate_call()
{
    const bctbx_list_t *calls = linphone_core_get_calls(lc);
    bool terminated = false;

    for (const bctbx_list_t *node = calls; node != NULL; node = node->next) {
        LinphoneCall *call = (LinphoneCall *)node->data;
        LinphoneCallState state = linphone_call_get_state(call);
        if (state == LinphoneCallOutgoingProgress ||
            state == LinphoneCallStreamsRunning    ||
            state == LinphoneCallOutgoingRinging   ||
            state == LinphoneCallConnected)         // ← add Connected state
        {
            linphone_core_terminate_call(lc, call);
            terminated = true;
        }
        else if (state == LinphoneCallIncomingReceived)
        {
            linphone_core_decline_call(lc, call, LinphoneReasonBusy);
            terminated = true;
        }
    }

    // Fallback: if nothing was terminated above, kill everything
    if (!terminated && linphone_core_get_calls_nb(lc) > 0)
    {
        qDebug() << "[terminate_call] Fallback: terminating all calls";
        linphone_core_terminate_all_calls(lc);
    }

    return true;
}

// ---------------------------------------------------------------------------
// terminate_incoming
// ---------------------------------------------------------------------------
bool Core::terminate_incoming()
{
    const bctbx_list_t *calls = linphone_core_get_calls(lc);
    int i = 0;
    for (const bctbx_list_t *node = calls; node != NULL; node = node->next) {
        LinphoneCall *call = (LinphoneCall *)node->data;
        LinphoneCallState state = linphone_call_get_state(call);
        if (i > 0 && state == LinphoneCallIncomingReceived)
            linphone_core_decline_call(lc, call, LinphoneReasonBusy);
        i++;
    }
    return true;
}

// ---------------------------------------------------------------------------
// Remaining unchanged methods
// ---------------------------------------------------------------------------

QList<QString> Core::last_call_log_fetch()
{
    const MSList *logs = linphone_core_get_call_logs(lc);
    if (!logs) return QList<QString>();

    LinphoneCallLog *log = (LinphoneCallLog *)logs->data;
    QList<QString> callDetails;
    if (log) {
        const LinphoneAddress *addr = linphone_call_log_get_remote_address(log);
        callDetails.append(linphone_address_as_string(addr));

        LinphoneCallDir dir = linphone_call_log_get_dir(log);
        switch (dir) {
        case LinphoneCallOutgoing: callDetails.append("Outgoing"); break;
        case LinphoneCallIncoming: callDetails.append("Incoming"); break;
        default:                   callDetails.append("Unknown");  break;
        }

        time_t t = linphone_call_log_get_start_date(log);
        QDateTime dt = QDateTime::fromMSecsSinceEpoch(static_cast<qint64>(t) * 1000);
        callDetails.append(dt.toString("HH:mm MMM-dd"));

        int totalSeconds = linphone_call_log_get_duration(log);
        callDetails.append(QString("%1:%2:%3")
                               .arg(totalSeconds / 3600,              2, 10, QChar('0'))
                               .arg((totalSeconds % 3600) / 60,       2, 10, QChar('0'))
                               .arg(totalSeconds % 60,                2, 10, QChar('0')));
    }
    qDebug() << callDetails;
    return callDetails;
}

bool Core::reject_call(LinphoneCore *lc, LinphoneCall *call)
{
    return (linphone_core_decline_call(lc, call, LinphoneReasonDeclined) == 0);
}

void Core::printSipAddress(void *data, void *user_data)
{
    LinphoneAddress *addr = (LinphoneAddress *)data;
    qDebug() << linphone_address_as_string(addr);
}

void Core::update_changes()
{
    linphone_core_clear_proxy_config(lc);
    QFile configFile(config_path);
    if (!configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Failed to open the linphone.json file!";
        return;
    }
    QString fileContent = configFile.readAll();
    configFile.close();

    Json::Value configData;
    Json::CharReaderBuilder readerBuilder;
    string errs;
    istringstream jsonStream(fileContent.toStdString());
    if (!Json::parseFromStream(readerBuilder, jsonStream, &configData, &errs)) {
        qDebug() << "Failed to parse JSON:" << QString::fromStdString(errs);
        return;
    }

    const Json::Value user_config = configData["current_user"];
    string regProxy       = user_config["identity"].asString();
    string regProxyServer = user_config["sip_address"].asString();

    qDebug() << "UPDATES" << regProxy.c_str() << regProxyServer.c_str();
    LinphoneProxyConfig *cfg = linphone_core_create_proxy_config(lc);
    LinphoneAddress *adr = linphone_address_new(regProxy.c_str());
    linphone_proxy_config_edit(cfg);
    linphone_proxy_config_set_server_addr(cfg, regProxyServer.c_str());
    linphone_proxy_config_set_identity_address(cfg, adr);
    linphone_core_add_proxy_config(lc, cfg);
    linphone_core_set_default_proxy_config(lc, cfg);
    linphone_proxy_config_done(cfg);

    proxies.clear();
    const MSList *proxyList = linphone_core_get_proxy_config_list(lc);
    const MSList *proxy = proxyList;
    while (proxy) {
        proxies.append((LinphoneProxyConfig *)proxy->data);
        proxy = proxy->next;
    }
}

LinphoneConference *Core::get_existing_conference()
{
    LinphoneConference *conference = linphone_core_get_conference(lc);
    if (!conference)
        qWarning() << "No existing conference found.";
    return conference;
}

LinphoneCall *Core::initiate_call(const QString &participant)
{
    return linphone_core_invite(lc, participant.toUtf8().constData());
}

bool Core::is_in_conference()
{
    return linphone_core_is_in_conference(lc);
}

bool Core::check_final_call()
{
    return (linphone_core_get_calls_nb(lc) == 0);
}

bool Core::change_record(bool res)
{
    record_var = res;
    qDebug() << "RECORD_VAR:" << record_var;
    return true;
}

int Core::get_no_calls()
{
    return linphone_core_get_calls_nb(lc);
}

LinphoneProxyConfig *Core::createNewProxy() const
{
    return linphone_core_create_proxy_config(lc);
}

void Core::addProxy(LinphoneProxyConfig *cfg)
{
    linphone_core_add_proxy_config(lc, cfg);
    proxies.append(cfg);
}

void Core::removeProxy(LinphoneProxyConfig *cfg)
{
    linphone_core_remove_proxy_config(lc, cfg);
    proxies.removeAll(cfg);
}

void Core::iterate()
{
    linphone_core_iterate(lc);
}

void Core::onRegistrationStateChanged(LinphoneProxyConfig *cfg, LinphoneRegistrationState state)
{
    emit registrationStateChanged(QLProxy(cfg), state);
}

void Core::logprintf()
{
    if (linphone_core_get_calls_nb(lc) == 0) {
        LinphoneConference *cnf = linphone_core_get_conference(lc);
        if (cnf)
            linphone_core_terminate_conference(lc);
    }
}

int Core::writeContentToFile(const QString &filePath, const QString &content)
{
    QFile file(filePath);
    if (file.exists()) {
        qDebug() << "File already exists:" << filePath;
        return 0;
    }
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << content;
        file.close();
        qDebug() << "Content written to:" << filePath;
        return 0;
    }
    qDebug() << "Error: Could not open file for writing:" << filePath;
    return -1;
}

void Core::read_ips(QHash<int, QString> &contact_list)
{
    QFile configFile(config_path);
    if (!configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Failed to open config file!";
        return;
    }
    QString fileContent = configFile.readAll();
    configFile.close();

    Json::Value configData;
    Json::CharReaderBuilder readerBuilder;
    string errs;
    istringstream jsonStream(fileContent.toStdString());
    if (!Json::parseFromStream(readerBuilder, jsonStream, &configData, &errs)) {
        qDebug() << "Failed to parse JSON:" << QString::fromStdString(errs);
        return;
    }

    const Json::Value buddy_list = configData["contacts"];
    for (auto &entry : buddy_list) {
        QString id  = entry["address"].asString().c_str();
        int index   = entry["index"].asInt();
        contact_list[index] = id;
    }
}

void Core::read_buddy_list_conf(QHash<QString, int> &contact_list,
                                QHash<int, QString> &IPs,
                                vector<vector<string>> &custom_conference_list)
{
    QFile configFile(config_path);
    if (!configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Failed to open config file!";
        return;
    }
    QString fileContent = configFile.readAll();
    configFile.close();

    Json::Value configData;
    Json::CharReaderBuilder readerBuilder;
    string errs;
    istringstream jsonStream(fileContent.toStdString());
    if (!Json::parseFromStream(readerBuilder, jsonStream, &configData, &errs)) {
        qDebug() << "Failed to parse JSON:" << QString::fromStdString(errs);
        return;
    }

    const Json::Value default_host = configData["default_host"];
    QString present_host = default_host["present_host"].asString().c_str();

    const Json::Value buddy_list = configData["contacts"];
    for (auto &entry : buddy_list) {
        QString id = entry["address"].asString().c_str();
        int index  = entry["index"].asInt();
        contact_list[id] = index;
    }

    for (int i = 1; i <= 16; i++) {
        vector<string> conl;
        string temp  = "cust_conf" + std::to_string(i);
        string temp2 = "flight_peers_" + std::to_string(i);

        const Json::Value configurations = configData[temp.c_str()];
        const Json::Value flight_peers   = configData[temp2.c_str()];

        for (auto &entry : configurations) {
            cout << entry.asString();
            conl.push_back(entry.asString());
        }
        for (auto &entry : flight_peers) {
            cout << entry.asString();
            QList<QString> entryStr = QString::fromStdString(entry.asString()).split(".");
            QList<QString> ip       = IPs[entryStr[1].toInt()].split(".");
            QString fip = present_host + entryStr[0] + "." + ip.last();
            conl.push_back(fip.toStdString());
        }
        custom_conference_list.push_back(conl);
    }
}

void Core::read_buddy_list(QHash<QString, int> &contact_list)
{
    QFile configFile(config_path);
    if (!configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Failed to open config file!";
        return;
    }
    QString fileContent = configFile.readAll();
    configFile.close();

    Json::Value configData;
    Json::CharReaderBuilder readerBuilder;
    string errs;
    istringstream jsonStream(fileContent.toStdString());
    if (!Json::parseFromStream(readerBuilder, jsonStream, &configData, &errs)) {
        qDebug() << "Failed to parse JSON:" << QString::fromStdString(errs);
        return;
    }

    const Json::Value buddy_list = configData["contacts"];
    for (auto &entry : buddy_list) {
        QString id = entry["address"].asString().c_str();
        int index  = entry["index"].asInt();
        contact_list[id] = index;
    }
}

QSet<QString> Core::isSipAddressInCall()
{
    const bctbx_list_t *calls = linphone_core_get_calls(lc);
    QSet<QString> call_set;
    for (const bctbx_list_t *node = calls; node != nullptr; node = node->next) {
        LinphoneCall *call = (LinphoneCall *)node->data;
        call_set.insert(QString::fromUtf8(
            linphone_address_as_string(linphone_call_get_remote_address(call))));
    }
    return call_set;
}