#pragma once

#include <HyperionConfig.h>

#include <QObject>
#include <QJsonDocument>
#include <QSharedPointer>
#include <QSize>
#include <QString>
#include <QVector>

#include <utils/ColorRgb.h>
#include <utils/Components.h>
#include <utils/Image.h>
#include <utils/settings.h>

#include <hyperion/PriorityMuxer.h>

///
/// @brief Abstract view on a Hyperion instance.
///
/// Libraries that only interact with a running instance (black border, forwarder, LED device wrapper,
/// effect engine, ...) depend on this interface instead of the concrete Hyperion class,
/// so they don't need to link the "hyperion" target.
///
class IHyperion : public QObject
{
	Q_OBJECT

public:
	explicit IHyperion(QObject* parent = nullptr);
	~IHyperion() override = default;

	virtual quint8 getInstanceIndex() const = 0;
	virtual QSize getLedGridSize() const = 0;
	virtual QSharedPointer<PriorityMuxer> getMuxerInstance() = 0;
	virtual QJsonDocument getSetting(settings::type type) const = 0;
	virtual unsigned updateSmoothingConfig(unsigned id, int settlingTime_ms = 200, double ledUpdateFrequency_hz = 25.0, unsigned updateDelay = 0) = 0;

public slots:
	virtual void refreshUpdate() const = 0;
	virtual int getLedCount() const = 0;
	virtual int getLatchTime() const = 0;
	virtual void registerInput(int priority, hyperion::Components component, const QString& origin = "System", const QString& owner = "", unsigned smooth_cfg = 0) = 0;
	virtual bool setInput(int priority, const QVector<ColorRgb>& ledColors, int timeout_ms = PriorityMuxer::ENDLESS, bool clearEffect = true) = 0;
	virtual bool setInputImage(int priority, const Image<ColorRgb>& image, int64_t timeout_ms = PriorityMuxer::ENDLESS, bool clearEffect = true) = 0;
	virtual int getCurrentPriority() const = 0;
	virtual PriorityMuxer::InputInfo getPriorityInfo(int priority) const = 0;
	virtual int isComponentEnabled(hyperion::Components comp) const = 0;
	virtual void setNewComponentState(hyperion::Components component, bool state) = 0;

signals:
	/// Emitted when a priority channel is actively cleared (not on timeout)
	void channelCleared(int priority);

	/// Emitted when all priority channels are actively cleared (not on timeout)
	void allChannelsCleared();

	/// Emitted whenever a user requests a component state change
	void compStateChangeRequest(hyperion::Components component, bool enabled);

	/// Emitted when a new system proto image should be forwarded
	void forwardSystemProtoMessage(const QString&, const Image<ColorRgb>&);

	/// Emitted when a new V4l proto image should be forwarded
	void forwardV4lProtoMessage(const QString&, const Image<ColorRgb>&);

	/// Emitted when a new Audio proto image should be forwarded
	void forwardAudioProtoMessage(const QString&, const Image<ColorRgb>&);

#if defined(ENABLE_FLATBUF_SERVER) || defined(ENABLE_PROTOBUF_SERVER)
	/// Emitted when a new Flat-/Proto- Buffer image should be forwarded
	void forwardBufferMessage(const QString&, const Image<ColorRgb>&);
#endif

	/// Emitted whenever a config part changed
	void settingsChanged(settings::type type, const QJsonDocument& data);
};
