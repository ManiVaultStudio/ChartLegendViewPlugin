#include "SettingsAction.h"
#include "ChartLegendViewPlugin.h"
#include "QtTooltipKit.h"

#include <QColor>

using namespace mv::gui;

SettingsAction::SettingsAction(ChartLegendViewPlugin& chartLegendViewPlugin) :
    WidgetAction(&chartLegendViewPlugin, "ChartLegendViewPlugin Chart"),
    _colorSettingsHolder(*this)
{
    // Keep these names stable so saved ManiVault projects retain their settings.
    setSerializationName("Legend:Settings");
    _colorSettingsHolder.getColorDatasetAction().setSerializationName("Legend:ColorDataset");
    _colorSettingsHolder.getDimensionSelectionAction().setSerializationName("Legend:DimensionSelection");
    _colorSettingsHolder.getColorMapAction().setSerializationName("Legend:Colormap");
    _colorSettingsHolder.getClusterSelectionString().setSerializationName("Legend:ClusterSelectionString");
    _colorSettingsHolder.getDimSelectionString().setSerializationName("Legend:DimSelectionString");
    _colorSettingsHolder.getSelectionStringList().setSerializationName("Legend:SelectionStringList");
    _colorSettingsHolder.getSelectionColorAction().setSerializationName("Legend:SelectionColorAction");
    _colorSettingsHolder.getDelimiterString().setSerializationName("Legend:Delimiter");
    _colorSettingsHolder.getConstantColorAction().setSerializationName("Legend:ConstantColorAction");
    _colorSettingsHolder.getColorMapAction().initialize("Viridis");
    _colorSettingsHolder.getChartTitleAction().setSerializationName("Legend:ChartTitle");

    // Configure labels and tooltips shown in the settings panel.
    _colorSettingsHolder.getColorDatasetAction().setIconByName("palette");
    qttooltipkit::set(_colorSettingsHolder.getColorDatasetAction(), tr("Color dataset"), tr("Choose the clusters or numeric values shown in the legend. In a linked view this follows the scatterplot."));
    qttooltipkit::set(_colorSettingsHolder.getDimensionSelectionAction(), tr("Numeric dimension"), tr("Choose which numeric field the legend displays."));
    qttooltipkit::set(_colorSettingsHolder.getClusterSelectionString(), tr("Selected cluster names"), tr("Names of clusters to highlight in the legend."));
    qttooltipkit::set(_colorSettingsHolder.getDimSelectionString(), tr("Selected dimensions"), tr("Names of numeric dimensions to highlight."));
    _colorSettingsHolder.getSelectionColorAction().setIconByName("highlighter");
    qttooltipkit::set(_colorSettingsHolder.getSelectionColorAction(), tr("Selection highlight"), tr("Marks selected legend entries. In a linked workspace, this follows the scatterplot selection color."));
    qttooltipkit::set(_colorSettingsHolder.getSelectionStringList(), tr("Legend entries"), tr("Choose which entries are highlighted."));
    _colorSettingsHolder.getColorMapAction().setIconByName("palette");
    qttooltipkit::set(_colorSettingsHolder.getColorMapAction(), tr("Numeric color scale"), tr("Choose the gradient used to represent numeric values in the legend."));
    qttooltipkit::set(_colorSettingsHolder.getDelimiterString(), tr("Name separator"), tr("Separate multiple names in the linked selection text."));
    _colorSettingsHolder.getDelimiterString().setString(",");
    qttooltipkit::set(_colorSettingsHolder.getConstantColorAction(), tr("Fallback color"), tr("Color used when an entry has no color from the dataset."));
    qttooltipkit::set(_colorSettingsHolder.getChartTitleAction(), tr("Legend title"), tr("Heading shown above the legend."));
    _colorSettingsHolder.getChartTitleAction().setString("Chart Title");

    // Set the default widget type and initial highlight color for each action.
    _colorSettingsHolder.getColorDatasetAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _colorSettingsHolder.getDimensionSelectionAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _colorSettingsHolder.getClusterSelectionString().setDefaultWidgetFlags(StringAction::LineEdit);
    _colorSettingsHolder.getDimSelectionString().setDefaultWidgetFlags(StringAction::LineEdit);
    _colorSettingsHolder.getSelectionStringList().setDefaultWidgetFlags(OptionsAction::ComboBox);
    _colorSettingsHolder.getSelectionColorAction().setDefaultWidgetFlags(ColorAction::Picker);
    _colorSettingsHolder.getDelimiterString().setDefaultWidgetFlags(StringAction::LineEdit);
    _colorSettingsHolder.getChartTitleAction().setDefaultWidgetFlags(StringAction::LineEdit);
    _colorSettingsHolder.getConstantColorAction().setDefaultWidgetFlags(ColorAction::Picker);
    _colorSettingsHolder.getSelectionColorAction().setColor(QColor(0, 162, 237, 255));

    _colorSettingsHolder.getColorMapAction().setDefaultWidgetFlags(ColorMap1DAction::Default);
}

SettingsAction::ColorSettingsHolder::ColorSettingsHolder(SettingsAction& settingsAction) :
    VerticalGroupAction(&settingsAction, "Cluster data options"),
    _colorDatasetAction(this, "Cluster dataset"),
    _selectionStringList(this, "Selection string list"),
    _clusterSelectionString(this, "Cluster Selection string"),
    _delimiterString(this, "Delimiter"),
    _selectionColorAction(this, "Selection color"),
    _dimensionSelectionAction(this, "Select dimension"),
    _colorMapAction(this, "Color map"),
    _constantColorAction(this, "Point dataset"),
    _dimSelectionString(this, "Dimension Selection string"),
    _chartTitleAction(this, "Chart Title")
{
    setText("Color Options");
    setIcon(mv::util::StyledIcon("braille"));
    setPopupSizeHint(QSize(500, 0));
    setConfigurationFlag(WidgetAction::ConfigurationFlag::Default);
    addAction(&_colorDatasetAction);
    addAction(&_selectionStringList);
    addAction(&_clusterSelectionString);
    addAction(&_delimiterString);
    addAction(&_selectionColorAction);
    addAction(&_dimensionSelectionAction);
    addAction(&_dimSelectionString);
    addAction(&_colorMapAction);
}

void SettingsAction::fromVariantMap(const QVariantMap& variantMap)
{
    WidgetAction::fromVariantMap(variantMap);

    auto& picker = _colorSettingsHolder.getColorDatasetAction();
    const auto savedDataset = variantMap.value(picker.getSerializationName()).toMap();
    if (!savedDataset.isEmpty()) {
        picker.mv::gui::WidgetAction::fromVariantMap(savedDataset);
        picker.setCurrentDataset(savedDataset.value(QStringLiteral("Value")).toString());
    }
    _colorSettingsHolder.getDimensionSelectionAction().fromParentVariantMap(variantMap);
    _colorSettingsHolder.getColorMapAction().fromParentVariantMap(variantMap);
    _colorSettingsHolder.getClusterSelectionString().fromParentVariantMap(variantMap);
    _colorSettingsHolder.getDimSelectionString().fromParentVariantMap(variantMap);
    _colorSettingsHolder.getSelectionStringList().fromParentVariantMap(variantMap);
    _colorSettingsHolder.getSelectionColorAction().fromParentVariantMap(variantMap);
    _colorSettingsHolder.getDelimiterString().fromParentVariantMap(variantMap);
    _colorSettingsHolder.getChartTitleAction().fromParentVariantMap(variantMap);
    _colorSettingsHolder.getConstantColorAction().fromParentVariantMap(variantMap);
}

QVariantMap SettingsAction::toVariantMap() const
{
    QVariantMap variantMap = WidgetAction::toVariantMap();
    _colorSettingsHolder.getColorDatasetAction().insertIntoVariantMap(variantMap);
    _colorSettingsHolder.getDimensionSelectionAction().insertIntoVariantMap(variantMap);
    _colorSettingsHolder.getColorMapAction().insertIntoVariantMap(variantMap);
    _colorSettingsHolder.getClusterSelectionString().insertIntoVariantMap(variantMap);
    _colorSettingsHolder.getDimSelectionString().insertIntoVariantMap(variantMap);
    _colorSettingsHolder.getSelectionStringList().insertIntoVariantMap(variantMap);
    _colorSettingsHolder.getSelectionColorAction().insertIntoVariantMap(variantMap);
    _colorSettingsHolder.getDelimiterString().insertIntoVariantMap(variantMap);
    _colorSettingsHolder.getChartTitleAction().insertIntoVariantMap(variantMap);
    _colorSettingsHolder.getConstantColorAction().insertIntoVariantMap(variantMap);

    return variantMap;
}
