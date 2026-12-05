#pragma once

#ifndef PCH_ENABLED
	#include <QString>
	#include <QJsonObject>
	#include <QJsonArray>
	#include <QSize>

	#include <ctime>
	#include <vector>
#endif

#include <image/ColorRgb.h>

namespace Json { class Value; }

class LedString
{

public:
	enum class ColorOrder
	{
		ORDER_RGB, ORDER_RBG, ORDER_GRB, ORDER_BRG, ORDER_GBR, ORDER_BGR
	};

	enum class WeightDirection
	{
		NONE, TOP, BOTTOM, LEFT, RIGHT
	};

	static QString colorOrderToString(ColorOrder colorOrder);
	static ColorOrder stringToColorOrder(const QString& order);
	static WeightDirection stringToWeightDirection(const QString& direction);

	struct Led
	{
		double minX_frac;
		double maxX_frac;
		double minY_frac;
		double maxY_frac;

		bool disabled;
		int group;

		WeightDirection weightDirection = WeightDirection::NONE;
		double weightFalloff = 0.0;
	};

	std::vector<Led>& leds();
	const std::vector<Led>& leds() const;

	bool hasDisabled = false;

	static ColorOrder createColorOrder(const QJsonObject& deviceConfig);
	static LedString createLedString(const QJsonArray& ledConfigArray, const ColorOrder deviceOrder);
	static QSize getLedLayoutGridSize(const QJsonArray& ledConfigArray);

private:
	std::vector<Led> mLeds;
};
