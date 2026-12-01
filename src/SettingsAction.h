#pragma once

#include <actions/WidgetAction.h>
#include <actions/ColorAction.h>
#include <actions/StringAction.h>
#include <actions/VerticalGroupAction.h>
#include <actions/OptionAction.h>
#include <actions/OptionsAction.h>
#include <actions/DatasetPickerAction.h>
#include <PointData/DimensionPickerAction.h>
#include <actions/ColorMap1DAction.h>
#include <QVariantMap>

class ChartLegendViewPlugin;

class SettingsAction : public mv::gui::WidgetAction
{
public:

    /** User configurable options for the chart legend. */
    class ColorSettingsHolder : public mv::gui::VerticalGroupAction
    {
    public:
        ColorSettingsHolder(SettingsAction& settingsAction);

        const mv::gui::DatasetPickerAction& getColorDatasetAction() const { return _colorDatasetAction; }
        mv::gui::DatasetPickerAction& getColorDatasetAction() { return _colorDatasetAction; }

        const mv::gui::OptionsAction& getSelectionStringList() const { return _selectionStringList; }
        mv::gui::OptionsAction& getSelectionStringList() { return _selectionStringList; }

        const mv::gui::ColorAction& getSelectionColorAction() const { return _selectionColorAction; }
        mv::gui::ColorAction& getSelectionColorAction() { return _selectionColorAction; }

        const mv::gui::StringAction& getClusterSelectionString() const { return _clusterSelectionString; }
        mv::gui::StringAction& getClusterSelectionString() { return _clusterSelectionString; }

        const mv::gui::StringAction& getDelimiterString() const { return _delimiterString; }
        mv::gui::StringAction& getDelimiterString() { return _delimiterString; }

        const DimensionPickerAction& getDimensionSelectionAction() const { return _dimensionSelectionAction; }
        DimensionPickerAction& getDimensionSelectionAction() { return _dimensionSelectionAction; }

        const mv::gui::ColorMap1DAction& getColorMapAction() const { return _colorMapAction; }
        mv::gui::ColorMap1DAction& getColorMapAction() { return _colorMapAction; }

        const mv::gui::StringAction& getDimSelectionString() const { return _dimSelectionString; }
        mv::gui::StringAction& getDimSelectionString() { return _dimSelectionString; }

        const mv::gui::ColorAction& getConstantColorAction() const { return _constantColorAction; }
        mv::gui::ColorAction& getConstantColorAction() { return _constantColorAction; }

        const mv::gui::StringAction& getChartTitleAction() const { return _chartTitleAction; }
        mv::gui::StringAction& getChartTitleAction() { return _chartTitleAction; }

    protected:
        mv::gui::DatasetPickerAction _colorDatasetAction;
        mv::gui::OptionsAction _selectionStringList;
        mv::gui::StringAction _clusterSelectionString;
        mv::gui::StringAction _delimiterString;
        mv::gui::ColorAction _selectionColorAction;
        DimensionPickerAction _dimensionSelectionAction;
        mv::gui::ColorMap1DAction _colorMapAction;
        mv::gui::ColorAction _constantColorAction; // Retained for serialized settings compatibility.
        mv::gui::StringAction _dimSelectionString;
        mv::gui::StringAction _chartTitleAction;
    };

    /** Construct the settings action owned by the chart legend plugin. */
    explicit SettingsAction(ChartLegendViewPlugin& chartLegendViewPlugin);
    ColorSettingsHolder& getColorSettingsHolder() { return _colorSettingsHolder; }

public: // Serialization
    void fromVariantMap(const QVariantMap& variantMap) override;
    QVariantMap toVariantMap() const override;

protected:
    ColorSettingsHolder _colorSettingsHolder;
    friend class ChannelAction;
};
