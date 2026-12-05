#pragma once

#include <HyperionConfig.h>

#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>
#include <QString>

#include <utils/ColorRgb.h>
#include <utils/Components.h>
#include <utils/Image.h>
#include <utils/settings.h>

#include <hyperion/PriorityMuxer.h>

///
/// @brief Abstract view on a Hyperion instance.
///
/// Libraries that only need to interact with a running instance (e.g. the message forwarder)
/// depend on this interface instead of the concrete Hyperion class, so they don't have to link the "hyperion" target.
///
class IHyperion : public QObject
{
	Q_OBJECT

public:
	explicit IHyperion(QObject* parent = nullptr);
	~IHyperion() override = default;

	/// @brief Get the instance index
	virtual quint8 getInstanceIndex() const = 0;

	/// @brief Get the priority muxer of this instance
	virtual PriorityMuxer* getMuxerInstance() = 0;

	/// @brief Get the currently visible priority
	virtual int getCurrentPriority() const = 0;

	/// @brief Get the input info of the given priority
	virtual PriorityMuxer::InputInfo getPriorityInfo(int priority) const = 0;

	/// @brief Get the setting of the given type
	virtual QJsonDocument getSetting(settings::type type) const = 0;

public slots:
	/// @brief Updates the priority muxer and (re)writes the led colors
	virtual void update() = 0;

	/// @brief Set a new state of a component
	virtual void setNewComponentState(hyperion::Components component, bool state) = 0;

signals:
	///
	/// @brief Emits whenever a user request a component state change, it's up the component to listen
	/// 	   and update the component state at the componentRegister
	/// @param component  The component from enum
	/// @param enabled    The new state of the component
	///
	void compStateChangeRequest(hyperion::Components component, bool enabled);

	/// Signal which is emitted, when a new json message should be forwarded
	void forwardJsonMessage(QJsonObject);

	/// Signal which is emitted, when a new system proto image should be forwarded
	void forwardSystemProtoMessage(const QString&, const Image<ColorRgb>&);

	/// Signal which is emitted, when a new V4l proto image should be forwarded
	void forwardV4lProtoMessage(const QString&, const Image<ColorRgb>&);

	/// Signal which is emitted, when a new Audio proto image should be forwarded
	void forwardAudioProtoMessage(const QString&, const Image<ColorRgb>&);

#if defined(ENABLE_FLATBUF_SERVER) || defined(ENABLE_PROTOBUF_SERVER)
	/// Signal which is emitted, when a new Flat-/Proto- Buffer image should be forwarded
	void forwardBufferMessage(const QString&, const Image<ColorRgb>&);
#endif

	///
	/// @brief Emits whenever a config part changed. SIGNAL PIPE helper for SettingsManager -> HyperionDaemon
	/// @param type   The settings type from enum
	/// @param data   The data as QJsonDocument
	///
	void settingsChanged(settings::type type, const QJsonDocument& data);
};
