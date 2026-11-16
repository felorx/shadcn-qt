# Chart and DataTable

Both widgets are dependency-free: `Chart` paints with `QPainter` and `DataTable`
wraps a sorted, filterable `QAbstractItemModel`. They are not substitutes for
QtCharts or a modelling layer; they cover the shadcn/ui preview behaviour without
adding a dependency to the core package.

## Chart

```python
from shadcn_qt import Chart

chart = Chart(chart_type="bar", values="12, 28, 18, 42, 34")
chart.showGrid = True          # y-axis tick labels and reference lines
```

| Behaviour | Detail |
|---|---|
| Series | `line` or `bar`, chosen with `chartType` |
| Data | Comma-separated string or any iterable of numbers; an empty string means "no data" |
| Grid | `showGrid` (default on) paints three reference lines and their value labels |
| Hover | The nearest point is highlighted and a value bubble follows the cursor |
| Empty state | Draws `No data` and reports `Empty chart` to assistive technology |
| Automation | `indexAt(x)`, `setHoveredIndex(i)`, `tooltipText(i)`, `valuesList()` |

The chart reserves a 34 px gutter for the axis labels when the grid is on, so
`plotRect()` — the area the series is drawn into — shrinks by that amount.

### Several series

`values` stays the primary series. `addSeries(name, values)` appends more, and
the chart paints them side by side (bars) or as parallel lines, with a legend
once there are two or more.

```python
chart = Chart(values="12, 28, 18, 42, 34")
chart.addSeries("Last week", "8, 20, 26, 30, 38")
chart.addSeries("Forecast", "16, 22, 30, 36, 44")

chart.seriesCount()          # 3
chart.series()               # [("", [...]), ("Last week", [...]), ...]
chart.tooltipText(3)         # "Series 1 42 · Last week 30 · Forecast 36"
chart.clearSeries()          # back to the primary series only
```

The primary series is labelled `Series 1` in the tooltip and legend, because
`values` carries no name. Series without an explicit `color` derive one from the
theme's primary colour by rotating the hue, so light and dark palettes both stay
readable.

## DataTable

```python
from shadcn_qt import DataTable

table = DataTable()
table.setRows(["Name", "Role"], [["Sam", "Designer"], ["Lin", "Developer"]])
table.rowActivated.connect(lambda row: print(table.rowData(row)))
table.activateRow(0)
```

| Behaviour | Detail |
|---|---|
| Sorting | Click a header, or call `sort_by("Name", ascending=False)`, through `QSortFilterProxyModel` |
| Filtering | `setFilterText("lin")` narrows the proxy model |
| Editing | `set_editable(True)` makes cells editable and `cellEdited(row, column, text)` reports the change |
| Column widths | `columnWidths()` and `setColumnWidths({...})` accept header labels or column indexes |
| Activation | Double-clicking a row, or calling `activateRow(row)`, emits `rowActivated(row)` |
| Row access | `headers()`, `rowData(row)`, and `accessibleDescription()` report shape |
| Empty state | `No rows`, or `No matching rows` when the filter hides everything |

Row indexes in `rowData()` and `rowActivated` are source-model indexes, so they
stay stable while the visible order changes through sorting and filtering.

Double-clicking an editable cell starts an edit instead of emitting
`rowActivated`, so the two interactions never fire together.

## What is still open

Virtualised data adapters, a delegate-based cell editor (for example a combo box
column), and a full charting API (axes with scales, stacked series, zoom) are
deliberately out of scope for Core; see the remaining hardening work in
`docs/STATUS.md`.
