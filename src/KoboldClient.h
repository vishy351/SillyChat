
#pragma once

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QString>
#include <QJsonArray>
#include <QTimer>

class GenerationSettings;

class KoboldClient : public QObject
{
    Q_OBJECT

public:
    explicit KoboldClient(QObject *parent = nullptr);

    void setServerUrl(const QString &url);
    QString serverUrl() const;

    void checkConnection();

    void generate(
        const QJsonArray &messages,
        const GenerationSettings &settings
    );

    void abortGeneration();
    void clearCache();

    void recoverGeneration(const QString &genkey);
    QString generationKey() const;

signals:
    void connectionChanged(
        bool connected,
        const QString &version
    );

    void cacheClearResult(
        bool success,
        const QString &message
    );

    void contextSizeChanged(
        int contextSize
    );

    void generationStarted();

    void generationToken(
        const QString &text
    );

    void generationFinished(
        const QString &text
    );

    void generationError(
        const QString &error
    );

    void recoveryUpdated(
        const QString &text
    );

    void recoveryFinished(
        const QString &text
    );

    void recoveryError(
        const QString &error
    );

private:
    QNetworkAccessManager networkManager;

    QString m_serverUrl;
    QString m_generationKey;

    QNetworkReply *generationReply = nullptr;
    QNetworkReply *recoveryReply = nullptr;

    QTimer recoveryTimer;

    QString streamedText;
    QByteArray streamBuffer;

    bool generationActive = false;
    bool recoveryActive = false;

    void checkRecoveryStatus();

    void processStreamData(
        const QByteArray &data
    );

    void processStreamLine(
        const QByteArray &line
    );

    static int findLastSentenceEnd(
        const QString &text
    );
};

