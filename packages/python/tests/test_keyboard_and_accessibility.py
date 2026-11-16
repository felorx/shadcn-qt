"""Keyboard interaction and accessibility metadata for composed widgets."""

import os

os.environ.setdefault("QT_QPA_PLATFORM", "offscreen")

import pytest


def _qt_enum(owner, name, group=""):
    from shadcn_qt import _qt

    return _qt.qt_enum(owner, name, group)


@pytest.fixture(scope="module")
def runtime():
    try:
        from shadcn_qt._qt import QtCore, QtGui, QtWidgets
    except ImportError as exc:
        pytest.skip(str(exc))
    app = QtWidgets.QApplication.instance() or QtWidgets.QApplication([])
    return app, QtCore, QtGui, QtWidgets


@pytest.fixture
def press(runtime):
    _, QtCore, QtGui, QtWidgets = runtime

    def send(widget, key_name, modifiers=None, text=""):
        key = _qt_enum(QtCore.Qt, key_name, "Key")
        if modifiers is None:
            modifiers = _qt_enum(QtCore.Qt, "NoModifier", "KeyboardModifier")
        event = QtGui.QKeyEvent(
            _qt_enum(QtCore.QEvent, "KeyPress", "Type"),
            key,
            modifiers,
            text,
        )
        QtWidgets.QApplication.sendEvent(widget, event)
        return event

    return send


@pytest.fixture
def settle(runtime):
    app = runtime[0]

    def flush(widget):
        widget.resize(420, 240)
        widget.show()
        widget.activateWindow()
        widget.setFocus()
        app.processEvents()
        return widget

    return flush


def test_qt_enum_resolves_flat_and_scoped_names(runtime):
    class Flat:
        KeyPress = "flat"

    class Scoped:
        class Type:
            KeyPress = "scoped"

    assert _qt_enum(Flat, "KeyPress", "Type") == "flat"
    assert _qt_enum(Scoped, "KeyPress", "Type") == "scoped"
    with pytest.raises(AttributeError):
        _qt_enum(Flat, "Key_NoSuchKey", "Key")


def test_accordion_arrow_keys_walk_between_headers(runtime, settle, press):
    from shadcn_qt.widgets import Accordion, Label

    app, _, _, _ = runtime
    accordion = settle(Accordion())
    for title in ("One", "Two", "Three"):
        accordion.addItem(Label(title), title)
    app.processEvents()
    triggers = accordion.triggers()
    assert len(triggers) == 3

    triggers[0].setFocus()
    app.processEvents()
    press(triggers[0], "Key_Down")
    app.processEvents()
    assert app.focusWidget() is triggers[1]

    press(triggers[1], "Key_End")
    app.processEvents()
    assert app.focusWidget() is triggers[2]

    press(triggers[2], "Key_Up")
    app.processEvents()
    assert app.focusWidget() is triggers[1]

    press(triggers[1], "Key_Home")
    app.processEvents()
    assert app.focusWidget() is triggers[0]

    press(triggers[0], "Key_Up")
    app.processEvents()
    assert app.focusWidget() is triggers[0]


def test_accordion_headers_describe_their_state(runtime, settle):
    from shadcn_qt.widgets import Accordion, Label

    accordion = settle(Accordion())
    accordion.addItem(Label("Body"), "Details")
    assert accordion.accessibleName() == "Accordion"
    assert accordion.accessibleDescription() == "1 section"
    accordion.addItem(Label("More"), "Second")
    assert accordion.accessibleDescription() == "2 sections"
    trigger = accordion.triggers()[0]
    assert trigger.accessibleName() == "Details: expanded"


def test_carousel_arrow_keys_change_slide(runtime, settle, press):
    from shadcn_qt.widgets import Carousel, Label

    app, _, _, _ = runtime
    carousel = settle(Carousel())
    for index in range(3):
        carousel.addWidget(Label(f"Slide {index}"))
    app.processEvents()
    assert carousel.accessibleDescription() == "Slide 1 of 3"

    carousel.setFocus()
    app.processEvents()
    press(carousel, "Key_Right")
    assert carousel.currentIndex() == 1
    assert carousel.accessibleDescription() == "Slide 2 of 3"

    press(carousel, "Key_Left")
    assert carousel.currentIndex() == 0

    press(carousel, "Key_End")
    assert carousel.currentIndex() == 2

    press(carousel, "Key_Home")
    assert carousel.currentIndex() == 0


def test_input_otp_backspace_walks_back(runtime, settle, press):
    from shadcn_qt.widgets import InputOTP

    app, _, _, _ = runtime
    otp = settle(InputOTP(length=4))
    app.processEvents()
    otp.setText("12")
    empty = otp.slot(2)
    assert empty is not None and not empty.text()

    empty.setFocus()
    app.processEvents()
    press(empty, "Key_Backspace")
    app.processEvents()
    assert otp.text() == "1"
    assert app.focusWidget() is otp.slot(1)

    press(otp.slot(1), "Key_Backspace")
    app.processEvents()
    assert otp.text() == ""


def test_input_otp_arrow_keys_move_between_slots(runtime, settle, press):
    from shadcn_qt.widgets import InputOTP

    app, _, _, _ = runtime
    otp = settle(InputOTP(length=4))
    app.processEvents()
    otp.focus_slot(0)
    app.processEvents()

    press(otp.slot(0), "Key_Right")
    app.processEvents()
    assert app.focusWidget() is otp.slot(1)

    press(otp.slot(1), "Key_End")
    app.processEvents()
    assert app.focusWidget() is otp.slot(3)

    press(otp.slot(3), "Key_Home")
    app.processEvents()
    assert app.focusWidget() is otp.slot(0)

    press(otp.slot(0), "Key_Left")
    app.processEvents()
    assert app.focusWidget() is otp.slot(0)


def test_input_otp_paste_fills_every_slot(runtime, settle, press):
    from shadcn_qt.widgets import InputOTP

    app, QtCore, _, QtWidgets = runtime
    otp = settle(InputOTP(length=6))
    app.processEvents()
    completions = []
    otp.complete.connect(completions.append)

    QtWidgets.QApplication.clipboard().setText("987654")
    otp.focus_slot(0)
    app.processEvents()
    press(
        otp.slot(0),
        "Key_V",
        _qt_enum(QtCore.Qt, "ControlModifier", "KeyboardModifier"),
    )
    app.processEvents()
    assert otp.text() == "987654"
    assert completions == ["987654"]


def test_input_otp_slots_are_named_for_assistive_tools(runtime, settle):
    from shadcn_qt.widgets import InputOTP

    otp = settle(InputOTP(length=4))
    assert otp.accessibleName() == "One-time code"
    names = [otp.slot(index).accessibleName() for index in range(4)]
    assert names == [f"Digit {index} of 4" for index in range(1, 5)]


def test_command_enter_activates_first_match(runtime, settle, press):
    from shadcn_qt.widgets import Command

    app, _, _, _ = runtime
    command = settle(Command())
    command.setItems(["Open file", "Close window"])
    app.processEvents()
    selections = []
    command.selected.connect(selections.append)

    command.search.setFocus()
    app.processEvents()
    press(command.search, "Key_Return")
    app.processEvents()
    assert selections == ["Open file"]


def test_command_down_arrow_moves_into_results(runtime, settle, press):
    from shadcn_qt.widgets import Command

    app, _, _, _ = runtime
    command = settle(Command())
    command.setItems(["Open file", "Close window"])
    app.processEvents()
    command.search.setFocus()
    app.processEvents()

    press(command.search, "Key_Down")
    app.processEvents()
    assert app.focusWidget() is command.list
    assert command.list.currentItem().text() == "Open file"

    command.search.setFocus()
    app.processEvents()
    press(command.search, "Key_Up")
    app.processEvents()
    assert command.list.currentItem().text() == "Close window"


def test_command_filters_results_and_names_them(runtime, settle):
    from shadcn_qt.widgets import Command

    app, _, _, _ = runtime
    command = settle(Command())
    command.setItems(["Open file", "Close window"])
    command.search.setText("win")
    app.processEvents()
    assert command.firstVisibleItem().text() == "Close window"
    assert command.accessibleName() == "Command menu"
    assert command.search.accessibleName() == "Command search"
    assert command.list.accessibleName() == "Command results"


def test_chart_describes_its_data(runtime):
    from shadcn_qt.widgets import Chart

    chart = Chart(chart_type="bar", values="1, 2, 3")
    assert chart.accessibleName() == "Chart"
    description = chart.accessibleDescription()
    assert "Bar chart" in description
    assert "3 values" in description
    chart.set_values([])
    assert chart.accessibleDescription() == "Empty chart"


def test_data_table_describes_its_shape(runtime):
    from shadcn_qt.widgets import DataTable

    table = DataTable()
    table.setRows(["Name", "Role"], [["Sam", "Designer"], ["Ada", "Admin"]])
    assert table.accessibleName() == "Data table"
    assert table.accessibleDescription() == "2 rows, 2 columns"


def test_stylesheet_draws_focus_rings():
    """Every focusable control that does not paint its own ring gets one from QSS."""

    from shadcn_qt import theme_stylesheet

    stylesheet = theme_stylesheet("light")
    for selector in (
        'QTableView[shadcn_qt_component="data-table"]:focus',
        'QTableWidget[shadcn_qt_component="table"]:focus',
        'QListView[shadcn_qt_component]:focus',
        'QTreeView[shadcn_qt_component]:focus',
        'QColumnView[shadcn_qt_component]:focus',
    ):
        assert selector in stylesheet, selector

def test_slider_paints_a_focus_ring(runtime):
    """A style sheet cannot outline a slider, so the widget paints its own ring."""

    _, _, _, QtWidgets = runtime
    from shadcn_qt import Slider

    host = QtWidgets.QWidget()
    layout = QtWidgets.QVBoxLayout(host)
    slider = Slider()
    slider.setMinimum(0)
    slider.setMaximum(100)
    slider.setValue(40)
    other = QtWidgets.QLineEdit()
    layout.addWidget(slider)
    layout.addWidget(other)
    host.show()
    host.activateWindow()
    host.setFocus()
    QtWidgets.QApplication.processEvents()
    other.setFocus()
    QtWidgets.QApplication.processEvents()
    unfocused = slider.grab().toImage()
    slider.setFocus()
    QtWidgets.QApplication.processEvents()
    focused = slider.grab().toImage()
    assert unfocused != focused
    host.close()
