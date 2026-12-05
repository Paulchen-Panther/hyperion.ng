#pragma once

#include <HyperionConfig.h>

#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>
#include <QList>
#include <QSize>
#include <QString>

#include <vector>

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

	/// @brief Get the size of the led grid
	virtual QSize getLedGridSize() const = 0;

	/// @brief Get the number of attached leds
	virtual int getLedCount() const = 0;

	/// @brief Get all active priorities
	virtual QList<int> getActivePriorities() const = 0;

	/// @brief Create or update a smoothing configuration, see Hyperion::updateSmoothingConfig
	virtual unsigned updateSmoothingConfig(unsigned id, int settlingTime_ms=200, double ledUpdateFrequency_hz=25.0, unsigned updateDelay=0) = 0;

	/// @brief Retrieve the image scan parameters of a led, see ImageProcessor::getScanParameters
	virtual bool getScanParameters(size_t led, double& hscanBegin, double& hscanEnd, double& vscanBegin, double& vscanEnd) const = 0;

	/// @brief Register a new input, see Hyperion::registerInput
	virtual void registerInput(int priority, hyperion::Components component, const QString& origin = "System", const QString& owner = "", unsigned smooth_cfg = 0) = 0;

	/// @brief Set led colors of a priority, see Hyperion::setInput
	virtual bool setInput(int priority, const std::vector<ColorRgb>& ledColors, int timeout_ms = PriorityMuxer::ENDLESS, bool clearEffect = true) = 0;

	/// @brief Set an image of a priority, see Hyperion::setInputImage
	virtual bool setInputImage(int priority, const Image<ColorRgb>& image, int64_t timeout_ms = PriorityMuxer::ENDLESS, bool clearEffect = true) = 0;

	/// @brief Clear a priority, see Hyperion::clear
	virtual bool clear(int priority, bool forceClearAll=false) = 0;

public slots:
	/// @brief Updates the priority muxer and (re)writes the led colors
	virtual void update() = 0;

	/// @brief Set a new state of a component
	virtual void setNewComponentState(hyperion::Components component, bool state) = 0;

signals:
	/// Signal which is emitted when a priority channel is actively cleared
	/// This signal will not be emitted when a priority channel time out
	void channelCleared(int priority);

	/// Signal which is emitted when all priority channels are actively cleared
	/// This signal will not be emitted when a priority channel time out
	void allChannelsCleared();

	/// Emits before thread quit is requested
	void finished();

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
