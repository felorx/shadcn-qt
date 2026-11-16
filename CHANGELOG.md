# Changelog

All notable changes to shadcn-qt Core are documented here. The project follows
[Semantic Versioning](https://semver.org/).

## Unreleased

### Added

- Shipped the PEP 561 `py.typed` marker so type checkers read the inline
  annotations; the distribution checks now fail when the wheel lacks it.
- Added a Windows CI job (PySide6, `offscreen`) and extended CI with a `ruff`
  job, a generated-artifact drift job, a package-content job, and a Qt binding
  matrix covering PySide6 and PyQt6. See `docs/STATUS.md`.
- Added reusable environment probes in `packages/python/tests/qt_env.py` so
  assertions about font metrics or rendered pixels skip instead of failing when
  the Qt platform exposes no font database.
- Screenshot baselines are now stored per platform
  (`tests/baselines/native_gallery/<platform>/`), with the existing flat files
  kept as the macOS and Linux fallback; `tools/update_native_gallery_baselines.py`
  gained a `--platform` option.
- Added the browser keyboard model to the composite widgets: `Accordion` moves
  focus between triggers with the arrow keys, `Home`, and `End`; `Carousel`
  changes slides from the keyboard and accepts focus; `InputOTP` supports
  `Backspace` in an empty slot, arrow-key slot traversal, and clipboard
  distribution; `Command` moves from the search field into its results with the
  arrow keys and activates them with `Return`.
- Added accessibility metadata with live descriptions: `Accordion` reports its
  section count, `Carousel` reports `Slide N of M`, `InputOTP` names each digit
  slot, and `Chart`/`DataTable` describe their current content.
- Added `packages/python/tests/test_keyboard_and_accessibility.py` with
  event-level coverage for the keyboard model and the accessibility metadata.
- Made focus visible on every focusable Core widget: `Slider` paints a ring
  around its groove, `Checkbox`, `RadioButton`, and `Switch` keep their painted
  indicator ring, and the item views (`DataTable`, `Command` results, lists,
  trees, column views) gained a `:focus` border in the generated style sheet.
- Added `tools/generate_component_reference.py` and the generated
  `apps/docs/components/reference.md`, which documents all 66 widgets with their
  component ids, C++ class, Designer properties, and variants; the artifacts CI
  job fails when the page drifts from the sources or when the Python and C++
  catalogs disagree.
- Added the `Keyboard and accessibility` guide page.
- Added sixty-six C++ widgets, one for every Python component — `ShadcnLabel`, `ShadcnBadge`, `ShadcnSeparator`,
  `ShadcnProgress`, `ShadcnSkeleton`, `ShadcnAlert`, `ShadcnTextArea`,
  `ShadcnSelect`, `ShadcnSlider`, `ShadcnCheckbox`, `ShadcnRadioButton`,
  `ShadcnTabs`, `ShadcnToggle`, `ShadcnTabPane`, `ShadcnButtonGroup`,
  `ShadcnToggleGroup`, `ShadcnInputGroup`, `ShadcnKbd`, `ShadcnEmpty`,
  `ShadcnBreadcrumb`, `ShadcnPagination`, `ShadcnTable`, `ShadcnScrollArea`,
  `ShadcnResizable`, `ShadcnNativeSelect`, `ShadcnDatePicker`, `ShadcnSwitch`,
  `ShadcnAvatar`, `ShadcnSpinner`, `ShadcnCollapsible`, `ShadcnAspectRatio`, and
  `ShadcnDirection`, `ShadcnAccordion`, `ShadcnRadioGroup`, `ShadcnField`,
  `ShadcnCalendar`, `ShadcnDialog`, `ShadcnAlertDialog`, `ShadcnSheet`,
  `ShadcnDrawer`, `ShadcnPopover`, `ShadcnTooltip`, `ShadcnCombobox`,
  `ShadcnInputOTP`, `ShadcnCarousel`, `ShadcnTypography`, `ShadcnDropdownMenu`,
  `ShadcnContextMenu`, `ShadcnMenubar`, `ShadcnToast`, `ShadcnSonner`,
  `ShadcnHoverCard`, `ShadcnNavigationMenu`, `ShadcnCommand`, `ShadcnItem`,
  `ShadcnMarker`, `ShadcnBubble`, `ShadcnAttachment`, `ShadcnMessage`,
  `ShadcnMessageScroller`, `ShadcnSidebar`, `ShadcnDataTable`, and `ShadcnChart`,
  alongside the original
  `ShadcnPushButton`, `ShadcnCard`,
  and `ShadcnInput` — that mirror the Python class vocabulary and repolish
  themselves when a choice property changes. `ShadcnSwitch` animates its thumb
  and `ShadcnAvatar` clips a pixmap to its circle, so both paint their own
  state instead of relying on the stylesheet alone.
- Added `packages/cpp/shadcn_qt/tests`, a QtTest suite for the C++ widgets, the
  `SHADCN_QT_BUILD_TESTS` CMake option, and a `cpp` CI job that builds against
  Qt 6 and runs the suite through CTest.
- Initialising the Qt resource bundle is now explicit
  (`shadcnQtEnsureResources()`), so an application that links the static library
  without touching a widget still finds `:/shadcn_qt/base_light.qss`.
- `Chart` paints optional reference lines with axis tick labels, highlights the
  hovered point with a value bubble, draws `No data` for an empty series, and
  exposes `indexAt()`, `hoveredIndex`, and `tooltipText()` for tests and
  programmatic highlighting; `showGrid` is a Designer property.
- `Chart` accepts extra series through `addSeries()`/`clearSeries()`: bars are
  grouped per slot, lines are drawn in parallel, a legend appears once there are
  two series, the tooltip reports every series at the hovered index, and the
  accessible description gains a `N series` prefix.
- `DataTable` gained `rowActivated(row)`, `activateRow()`, `headers()`, and
  `rowData()`, and paints an empty state that distinguishes `No rows` from
  `No matching rows`.
- `DataTable` gained `set_editable()`, the `cellEdited(row, column, text)`
  signal, `sort_by()`, and `columnWidths()`/`setColumnWidths()`, so a table can
  be edited and laid out without reaching into its models.
- Added `packages/python/tests/test_data_display.py` and the
  `Chart and DataTable` guide page.

### Changed

- `SHADCN_QT_BINDING` now matches binding names case-insensitively, so
  `pyqt6` selects `PyQt6` instead of raising `ValueError`.

### Fixed

- Kept the adopted calendar item delegate alive for the lifetime of the
  enhancement. Qt does not take ownership of an item delegate, so PyQt released
  the proxy immediately and `QCalendarWidget` silently fell back to
  `QStyledItemDelegate`.
- Detected `HLine`/`VLine` `QFrame` separators through the binding's enum
  members instead of reading a `.name` attribute. PyQt5 exposes frame shapes as
  plain integers and PyQt6 drops the short aliases, so separators were adopted
  as generic frames on both bindings.
- Guarded the high-DPI subprocess test against a missing Qt binding, which was
  the single failure that turned every CI run red after the binding-free check
  job ran the suite.
- Disposed the Gallery windows created by each test. The suite built a new
  `GalleryWindow` per test without destroying it, so every later
  `setStyleSheet` call repolished thousands of accumulated widgets and Qt 6
  intermittently crashed with an access violation.

## 0.2.6 - 2026-08-26

### Fixed

- Enforced the 32px `new-york` minimum for Core and adopted native combo popup
  rows even when a model `SizeHintRole`, custom delegate, `QFontComboBox`, or
  late delegate replacement reports a smaller height. Explicitly larger rows,
  custom delegate behavior, and reversible Native cleanup remain intact across
  PySide and PyQt.
- Applied native combo popup styling through `QAbstractItemView` so applications
  using a custom popup view receive the same option geometry and visual states.

## 0.2.5 - 2026-08-18

### Added

- Added an interactive launcher to the Gallery's `QMessageBox` preview so the
  real styled top-level dialog can be inspected without blocking the Gallery.
- Added `radius_base` to theme creation, global configuration, stylesheet
  rendering, and application theming. One pixel value now derives the complete
  `sm/md/lg/xl` radius family while preserving explicit per-tier overrides.
- Added a live global radius control and `--radius-base` option to the Gallery.

### Changed

- Connected custom-painted Checkbox, Calendar, DatePicker, Combo popup, and
  TabPane corners to the active semantic radius tokens. Shape-defining radio,
  slider, progress, scrollbar, and switch circles or pills remain geometric.

### Fixed

- Centered adopted `QMessageBox` titles while keeping supporting text
  left-aligned, balanced all four content margins, removed the empty icon
  column when no icon is present, and separated messages from action buttons.
- Removed duplicated right-side reservations from native and Core ComboBox,
  Date/Time editor, and SpinBox families, preserving usable value-editing
  areas at compact widths without shrinking their dropdown or step buttons.

## 0.2.4 - 2026-08-15

### Changed

- Added a semantic page-body border to `TabPane` and adopted native
  `QTabWidget` instances while keeping the active title-to-page connection
  open and visually continuous.

### Fixed

- Removed blank pixel seams where the active tab's outward lower shoulders
  meet the exposed horizontal page border by aligning the frame to the
  Bézier curves' actual intersections with the page top edge.
- Kept the shared page-frame overlay synchronized across current-tab changes,
  page stacking, resizing, native adoption, and reversible cleanup.

## 0.2.3 - 2026-08-15

### Fixed

- Removed the remaining focus-only QSS border that could intermittently wrap
  the selected `QTabWidget` title instead of following the outer Chrome-style
  connected-tab silhouette.
- Ensured explicitly mapped native `QTabWidget` instances using
  `shadcn_qt_component="tab-pane"` still install the shared deterministic tab
  painter while preserving the user-provided component property.
- Suppressed platform-added title focus rectangles without disabling keyboard
  focus or tab navigation, and restored the original platform attribute when
  native styling is disabled.

## 0.2.2 - 2026-08-15

### Added

- Added one-click Zinc, Blue, Violet, Emerald, Orange, and Rose color presets
  to the Gallery, with coordinated light/dark window, component-surface,
  action, input, border, and focus colors.
- Added the Gallery `--color-theme` option for launching directly into a
  color preset.

### Changed

- Tightened adopted `QGroupBox` spacing so its title and content share the
  same left alignment while retaining a compact frame inset.
- Updated the Gallery, theming documentation, native screenshot baselines,
  and the `developing-shadcn-qt` AI skill for the new visual contracts.

### Fixed

- Removed the inner rounded focus rectangle around selected `TabPane` and
  adopted `QTabWidget` titles; keyboard focus now follows the outer Chrome-style
  tab silhouette.

## 0.2.1 - 2026-08-15

### Added

- Added `configure_high_dpi()` as a public pre-`QApplication` initializer for
  consistent fractional scaling across PySide6, PyQt6, PySide2, and PyQt5.

### Changed

- Updated the Gallery, runnable examples, developer documentation, and the
  `developing-shadcn-qt` AI skill with the high-DPI startup contract.

### Fixed

- Preserved Windows 125%, 150%, and 175% display scales instead of allowing
  Qt 5 to round fractional scale factors to an oversized integer scale.
- Kept the selected `TabPane` and adopted `QTabWidget` page background
  connected to the active tab title in light and dark themes.

## 0.2.0 - 2026-08-15

### Added

- A searchable light/dark Gallery with dedicated previews for all 66 public
  Core components and the concrete native QtWidgets catalog.
- Opt-in, continuously applied, and reversible styling for existing QtWidgets
  applications, including forms, data views, containers, window chrome, and
  dialogs.
- Four stock-QtWidgets overview pages with eight committed light/dark screenshot
  baselines and perceptual regression tests.
- A Chrome-style `TabPane` component, with the same connected document-tab
  treatment available to adopted native `QTabWidget` instances.
- A standalone `developing-shadcn-qt` AI skill and installation guidance for
  Codex, Cursor, and other compatible agents.

### Changed

- Aligned the complete component catalog with the classic shadcn `new-york`
  geometry and interaction profile using the Zinc light/dark palette.
- Replaced font-backed UI symbols with centered, antialiased vector glyphs.
- Expanded the Gallery so native form and container controls can be inspected
  on individual pages while retaining the family overview pages.
- Made Gallery navigation group expansion configurable between single-click
  and double-click operation.

### Fixed

- Corrected clipped borders, focus rings, selected text, OTP sizing, popup
  placement, duplicate popup frames, and hover/selection contrast.
- Corrected combo-box press/release behavior so popup panels remain open after
  a normal click.
- Corrected arrow, close-button, calendar, toast, item-action, spin-box, and
  other glyph alignment across custom and native components.
- Prevented Qt-owned embedded editors, popup views, tab bars, page stacks, and
  tab buttons from receiving competing native frames or paint paths.

## 0.1.0 - 2026-08-14

- Initial public PyPI release of shadcn-qt Core with Python binding selection,
  semantic tokens, the 65-component baseline catalog, Qt Designer integration,
  C++ foundations, and GPL/commercial dual licensing.
