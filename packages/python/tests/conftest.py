"""Shared fixtures for the Qt test suite."""

import pytest

import qt_env


@pytest.fixture(autouse=True)
def dispose_top_level_widgets():
    """Delete windows a test leaves behind.

    Every test shares one ``QApplication``, and ``apply_theme()`` repolishes
    every live widget. Windows that outlive their test keep growing that set,
    which makes Qt 6 crash inside ``setStyleSheet()`` after a few hundred
    widgets. Queueing them for deletion here keeps the suite deterministic.
    """
    if not qt_env.qt_binding_available():
        yield
        return
    from shadcn_qt._qt import QtWidgets

    app = QtWidgets.QApplication.instance()
    if app is None:
        yield
        return
    before = set(app.topLevelWidgets())
    yield
    for widget in list(app.topLevelWidgets()):
        if widget in before:
            continue
        try:
            widget.close()
            widget.deleteLater()
        except RuntimeError:  # the wrapper's C++ object is already gone
            continue
