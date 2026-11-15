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
| Sorting | Clicking a header sorts through `QSortFilterProxyModel` |
| Filtering | `setFilterText("lin")` narrows the proxy model |
| Activation | Double-clicking a row, or calling `activateRow(row)`, emits `rowActivated(row)` |
| Row access | `headers()`, `rowData(row)`, and `accessibleDescription()` report shape |
| Empty state | `No rows`, or `No matching rows` when the filter hides everything |
Row indexes in `rowData()` and `rowActivated` are source-model indexes, so they
stay stable while the visible order changes through sorting and filtering.

## What is still open

Multi-series charts, high-volume or virtualised data adapters, and an editable
cell mode are deliberately out of scope for Core; see the remaining hardening
work in `docs/STATUS.md`.
