"""Chart painting aids and DataTable row handling."""

import os

os.environ.setdefault("QT_QPA_PLATFORM", "offscreen")

import pytest


@pytest.fixture(scope="module")
def runtime():
    try:
        from shadcn_qt._qt import QtCore, QtGui, QtWidgets
    except ImportError as exc:
        pytest.skip(str(exc))
    app = QtWidgets.QApplication.instance() or QtWidgets.QApplication([])
    return app, QtCore, QtGui, QtWidgets


@pytest.fixture
def settle(runtime):
    app = runtime[0]

    def flush(widget, width=420, height=240):
        widget.resize(width, height)
        widget.show()
        app.processEvents()
        return widget

    return flush


def test_chart_maps_coordinates_to_values(runtime, settle):
    from shadcn_qt.widgets import Chart

    _, _, _, _ = runtime
    chart = settle(Chart(values="1, 4, 2, 5"))
    bounds = chart._plot_rect()

    assert chart.index_at(bounds.left()) == 0
    assert chart.index_at(bounds.right()) == 3
    assert chart.index_at(bounds.center().x()) in (1, 2)
    assert chart.index_at(-50) == 0
    assert chart.index_at(bounds.right() + 500) == 3


def test_chart_hover_readout(runtime, settle):
    from shadcn_qt.widgets import Chart

    chart = settle(Chart(values="1, 4, 2, 5"))

    assert chart.tooltipText() == ""
    chart.set_hovered_index(2)
    assert chart.hovered_index() == 2
    assert chart.tooltipText() == "Value 2"
    assert chart.tooltipText(3) == "Value 5"
    assert chart.tooltipText(9) == ""

    chart.set_hovered_index(9)
    assert chart.hovered_index() == -1


def test_chart_grid_can_be_disabled(runtime, settle):
    from shadcn_qt.widgets import Chart

    chart = settle(Chart(values="2, 8, 3"))

    assert chart.showGrid is True
    wide_gutter = chart._plot_rect().left()
    chart.showGrid = False
    assert chart.get_show_grid() is False
    assert chart._plot_rect().left() < wide_gutter


def test_chart_renders_bars_lines_and_the_empty_state(runtime, settle):
    from shadcn_qt.widgets import Chart

    for chart_type in ("line", "bar"):
        chart = settle(Chart(chart_type=chart_type, values="3, 1, 4"))
        chart.set_hovered_index(1)
        assert not chart.grab().isNull()

    empty = settle(Chart(values=""))
    assert empty.accessibleDescription() == "Empty chart"
    assert empty.index_at(10) == -1
    assert empty.tooltipText() == ""
    assert not empty.grab().isNull()


def test_data_table_exposes_rows(runtime):
    from shadcn_qt.widgets import DataTable

    table = DataTable()
    table.setRows(["Name", "Role"], [["Sam", "Designer"], ["Lin", "Developer"]])

    assert table.headers() == ["Name", "Role"]
    assert table.rowData(0) == {"Name": "Sam", "Role": "Designer"}
    assert table.rowData(1) == {"Name": "Lin", "Role": "Developer"}
    assert table.accessibleDescription() == "2 rows, 2 columns"

    with pytest.raises(IndexError):
        table.rowData(5)


def test_data_table_announces_the_activated_row(runtime):
    from shadcn_qt.widgets import DataTable

    table = DataTable()
    table.setRows(["Name"], [["Sam"], ["Lin"], ["Ada"]])
    seen = []
    table.rowActivated.connect(seen.append)

    table.activateRow(1)

    assert seen == [1]
    assert table.selectionModel().selectedRows()[0].row() == 1


def test_data_table_empty_and_filtered_states_render(runtime, settle):
    from shadcn_qt.widgets import DataTable

    app = runtime[0]
    table = settle(DataTable())
    table.setRows(["Name"], [])
    assert not table.grab().isNull()

    table.setRows(["Name"], [["Sam"], ["Lin"]])
    table.setFilterText("Lin")
    app.processEvents()
    assert table._proxy_model.rowCount() == 1
    assert not table.grab().isNull()

    table.setFilterText("nobody")
    app.processEvents()
    assert table._proxy_model.rowCount() == 0
    assert not table.grab().isNull()


def test_chart_series_api(runtime, settle):
    from shadcn_qt.widgets import Chart

    chart = settle(Chart(values="1, 4, 2, 5"))
    assert chart.seriesCount() == 1
    assert chart.series() == [("", [1.0, 4.0, 2.0, 5.0])]
    assert chart.tooltipText(2) == "Value 2"

    chart.addSeries("Last week", "2, 3, 1, 4")
    assert chart.seriesCount() == 2
    assert chart.series()[1] == ("Last week", [2.0, 3.0, 1.0, 4.0])
    assert chart.accessibleDescription().startswith("Line chart, 2 series")
    assert chart.tooltipText(2) == "Series 1 2 · Last week 1"

    chart.clearSeries()
    assert chart.seriesCount() == 1
    assert "2 series" not in chart.accessibleDescription()


def test_chart_multi_series_shifts_the_plot_and_renders(runtime, settle):
    from shadcn_qt.widgets import Chart

    chart = settle(Chart(values="1, 2, 3"))
    single_top = chart._plot_rect().top()

    chart.addSeries("Compare", "3, 2, 1")
    assert chart._plot_rect().top() > single_top
    assert not chart.grab().isNull()

    bar = settle(Chart(chart_type="bar", values="1, 2, 3"))
    bar.addSeries("Compare", "3, 2, 1")
    bar.set_hovered_index(1)
    assert not bar.grab().isNull()


def test_data_table_sorts_and_sizes_columns(runtime):
    from shadcn_qt.widgets import DataTable

    table = DataTable()
    table.setRows(["Name", "Role"], [["Lin", "Designer"], ["Ada", "Admin"]])

    table.sort_by("Name")
    first = table._proxy_model.index(0, 0).data()
    assert first == "Ada"
    table.sort_by("Role", ascending=False)
    assert table._proxy_model.index(0, 1).data() == "Designer"

    table.setColumnWidths({"Name": 180, 1: 90})
    widths = table.columnWidths()
    assert widths["Name"] == 180
    assert widths["Role"] == 90

    with pytest.raises(KeyError):
        table.setColumnWidths({"Missing": 10})
    with pytest.raises(KeyError):
        table.sort_by("Missing")


def test_data_table_editing_reports_cell_changes(runtime):
    from shadcn_qt.widgets import DataTable

    table = DataTable()
    table.setRows(["Name"], [["Sam"]])
    assert table.is_editable() is False
    assert not table._source_model.item(0, 0).isEditable()

    changes = []
    table.cellEdited.connect(lambda row, column, text: changes.append((row, column, text)))

    table.set_editable(True)
    assert table._source_model.item(0, 0).isEditable()
    table._source_model.item(0, 0).setText("Ada")
    assert changes == [(0, 0, "Ada")]

    table.setRows(["Name"], [["Sam"]])
    assert changes == [(0, 0, "Ada")]
    assert table._source_model.item(0, 0).isEditable()

    table.set_editable(False)
    assert not table._source_model.item(0, 0).isEditable()
    assert table._source_model.item(0, 0).flags() is not None
