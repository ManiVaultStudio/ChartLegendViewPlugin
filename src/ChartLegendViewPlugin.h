#pragma once

#include <ViewPlugin.h>
#include <Dataset.h>
#include <actions/VerticalToolbarAction.h>

#include <QColor>
#include <QFrame>
#include <QVariantList>
#include <QVariantMap>

#include "SettingsAction.h"

/** Renders categorical cluster legends and numeric point-data color scales. */
class ChartLegendViewPlugin : public mv::plugin::ViewPlugin
{
    Q_OBJECT

public:
    explicit ChartLegendViewPlugin(const mv::plugin::PluginFactory* factory);

    ~ChartLegendViewPlugin() override = default;

    /** Called by the core after the view plugin has been created. */
    void init() override;

    /** Select the dataset to display. */
    void loadData(const mv::Datasets& datasets) override;

public: // Serialization
    /** Restore plugin settings from a serialized map. */
    void fromVariantMap(const QVariantMap& variantMap) override;

    /** Serialize plugin settings. */
    QVariantMap toVariantMap() const override;

public slots:
    /** Refresh the legend after point data changes. */
    void convertPointDataAndUpdateChart();
    /** Refresh the legend after cluster data changes. */
    void convertClusterDataAndUpdateChart();
    /** Rebuild the legend for the currently selected dataset. */
    void updateChart();

private:
    void clearChartFrame();
    void createNumericalChart(const QVariantList& chartData);
    void createCategoricalChart(const QVariantList& chartData);
    QColor selectColor(double value, double min, double max);

    mv::gui::VerticalToolbarAction _verticalToolbarAction;
    SettingsAction _settingsAction;
    QFrame* _legendWidget = nullptr;
    mv::Dataset<mv::DatasetImpl> _currentDataset;
};

/**
 * Factory that creates chart legend view plugin instances and registers their supported data types.
 */
class ChartLegendViewPluginFactory : public mv::plugin::ViewPluginFactory
{
    Q_INTERFACES(mv::plugin::ViewPluginFactory mv::plugin::PluginFactory)
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "studio.manivault.ChartLegendViewPlugin"
                      FILE "ChartLegendViewPlugin.json")

public:
    ChartLegendViewPluginFactory();

    /** Create an instance of the chart legend view plugin. */
    mv::plugin::ViewPlugin* produce() override;

    /** Return the data types supported by the chart legend view. */
    mv::DataTypes supportedDataTypes() const override;

    /**
     * Get plugin trigger actions given \p datasets
     * @param datasets Vector of input datasets
     * @return Vector of plugin trigger actions
     */
    mv::gui::PluginTriggerActions getPluginTriggerActions(const mv::Datasets& datasets) const override;
};
