#include <QtTest/QtTest>

#include <QApplication>
#include <QGraphicsOpacityEffect>
#include <QLabel>
#include <QDate>
#include <QVBoxLayout>
#include <QListWidget>
#include <QScrollBar>
#include <QListWidgetItem>
#include <QHeaderView>
#include <QProgressBar>
#include <QRegularExpression>

#include "shadcn_qt/ShadcnAlert.h"
#include "shadcn_qt/ShadcnAccordion.h"
#include "shadcn_qt/ShadcnAlertDialog.h"
#include "shadcn_qt/ShadcnAspectRatio.h"
#include "shadcn_qt/ShadcnAvatar.h"
#include "shadcn_qt/ShadcnCalendar.h"
#include "shadcn_qt/ShadcnCarousel.h"
#include "shadcn_qt/ShadcnCombobox.h"
#include "shadcn_qt/ShadcnCollapsible.h"
#include "shadcn_qt/ShadcnAttachment.h"
#include "shadcn_qt/ShadcnBubble.h"
#include "shadcn_qt/ShadcnChart.h"
#include "shadcn_qt/ShadcnCommand.h"
#include "shadcn_qt/ShadcnDataTable.h"
#include "shadcn_qt/ShadcnItem.h"
#include "shadcn_qt/ShadcnMarker.h"
#include "shadcn_qt/ShadcnMessage.h"
#include "shadcn_qt/ShadcnMessageScroller.h"
#include "shadcn_qt/ShadcnSidebar.h"
#include "shadcn_qt/ShadcnContextMenu.h"
#include "shadcn_qt/ShadcnHoverCard.h"
#include "shadcn_qt/ShadcnNavigationMenu.h"
#include "shadcn_qt/ShadcnSonner.h"
#include "shadcn_qt/ShadcnDropdownMenu.h"
#include "shadcn_qt/ShadcnMenubar.h"
#include "shadcn_qt/ShadcnToast.h"
#include "shadcn_qt/ShadcnField.h"
#include "shadcn_qt/ShadcnInputOTP.h"
#include "shadcn_qt/ShadcnPopover.h"
#include "shadcn_qt/ShadcnDialog.h"
#include "shadcn_qt/ShadcnDirection.h"
#include "shadcn_qt/ShadcnDrawer.h"
#include "shadcn_qt/ShadcnBadge.h"
#include "shadcn_qt/ShadcnBreadcrumb.h"
#include "shadcn_qt/ShadcnButtonGroup.h"
#include "shadcn_qt/ShadcnCard.h"
#include "shadcn_qt/ShadcnCheckbox.h"
#include "shadcn_qt/ShadcnDatePicker.h"
#include "shadcn_qt/ShadcnEmpty.h"
#include "shadcn_qt/ShadcnInput.h"
#include "shadcn_qt/ShadcnInputGroup.h"
#include "shadcn_qt/ShadcnKbd.h"
#include "shadcn_qt/ShadcnNativeSelect.h"
#include "shadcn_qt/ShadcnLabel.h"
#include "shadcn_qt/ShadcnPagination.h"
#include "shadcn_qt/ShadcnProgress.h"
#include "shadcn_qt/ShadcnPushButton.h"
#include "shadcn_qt/ShadcnRadioButton.h"
#include "shadcn_qt/ShadcnRadioGroup.h"
#include "shadcn_qt/ShadcnResizable.h"
#include "shadcn_qt/ShadcnScrollArea.h"
#include "shadcn_qt/ShadcnSelect.h"
#include "shadcn_qt/ShadcnSheet.h"
#include "shadcn_qt/ShadcnSlider.h"
#include "shadcn_qt/ShadcnSeparator.h"
#include "shadcn_qt/ShadcnSkeleton.h"
#include "shadcn_qt/ShadcnTabPane.h"
#include "shadcn_qt/ShadcnTabs.h"
#include "shadcn_qt/ShadcnSpinner.h"
#include "shadcn_qt/ShadcnSwitch.h"
#include "shadcn_qt/ShadcnTable.h"
#include "shadcn_qt/ShadcnTextArea.h"
#include "shadcn_qt/ShadcnToggle.h"
#include "shadcn_qt/ShadcnTypography.h"
#include "shadcn_qt/ShadcnTooltip.h"
#include "shadcn_qt/ShadcnToggleGroup.h"
#include "shadcn_qt/Theme.h"

using namespace shadcn_qt;

namespace {

QString componentOf(const QWidget& widget)
{
    return widget.property("shadcn_qt_component").toString();
}

} // namespace

class WidgetTest : public QObject {
    Q_OBJECT

private slots:
    void componentsTagThemselves();
    void labelKeepsKnownVariant();
    void labelRejectsUnknownVariant();
    void badgeExposesVariantVocabulary();
    void separatorSwitchesOrientation();
    void separatorRejectsUnknownOrientation();
    void progressMatchesThePythonShape();
    void skeletonPulses();
    void alertKeepsKnownVariant();
    void textAreaTogglesInvalid();
    void selectMarksItself();
    void sliderMatchesThePythonShape();
    void checkboxKeepsItsCheckedState();
    void radioButtonGroupsExclusively();
    void tabsTagTheirPages();
    void toggleKeepsItsChoices();
    void tabPaneUsesDocumentMode();
    void buttonGroupStampsPositions();
    void toggleGroupEmitsTheSelectedValue();
    void inputGroupWrapsALineEdit();
    void breadcrumbEmitsTheClickedValue();
    void paginationClampsToItsRange();
    void kbdAndEmptyCarryTheirDefaults();
    void tableAndScrollAreaUseTheirChrome();
    void nativeSelectAndDatePickerKeepTheirHeight();
    void switchAnimatesItsThumb();
    void avatarFallsBackToItsInitials();
    void spinnerKeepsItsIndeterminateRange();
    void aspectRatioDerivesHeightFromWidth();
    void directionFlipsTheLayout();
    void collapsibleTogglesItsContent();
    void dropdownMenuCollectsItsActions();
    void contextMenuAttachesToAWidget();
    void menubarGroupsItsMenus();
    void toastCarriesItsVariantAndCloses();
    void sonnerStacksItsToasts();
    void hoverCardAttachesToItsAnchor();
    void navigationMenuReportsItsChoice();
    void commandFiltersAndActivates();
    void itemAndMarkerCarryTheirText();
    void bubbleSwitchesItsAlignment();
    void attachmentReportsItsRemoval();
    void messagesScrollIntoTheirScroller();
    void sidebarCollapsesToARail();
    void dataTableExposesItsRows();
    void chartParsesItsValues();
    void accordionKeepsOneSectionOpen();
    void radioGroupReportsTheSelectedValue();
    void fieldShowsRequiredMarkerAndError();
    void calendarUsesTheQuietChrome();
    void dialogFramesItsContent();
    void alertDialogReportsItsChoice();
    void sheetAnchorsItselfToTheParent();
    void popoverAndTooltipAnchorBelowTheirTarget();
    void comboboxKeepsItsEditableChrome();
    void inputOtpAdvancesThroughItsSlots();
    void carouselStepsThroughItsSlides();
    void typographyCoversItsLevels();
    void themeLoadsTheGeneratedStylesheet();
};

void WidgetTest::componentsTagThemselves()
{
    const ShadcnLabel label(QStringLiteral("Body"));
    const ShadcnBadge badge;
    const ShadcnSeparator separator;
    const ShadcnProgress progress;
    const ShadcnSkeleton skeleton;
    const ShadcnAlert alert;
    const ShadcnTextArea textArea;
    const ShadcnSelect select;
    const ShadcnSlider slider;
    const ShadcnCheckbox checkbox;
    const ShadcnRadioButton radio;
    const ShadcnTabs tabs;
    const ShadcnToggle toggle;
    const ShadcnTabPane tabPane;
    const ShadcnButtonGroup buttonGroup;
    const ShadcnToggleGroup toggleGroup;
    const ShadcnInputGroup inputGroup;
    const ShadcnBreadcrumb breadcrumb;
    const ShadcnPagination pagination;
    const ShadcnKbd kbd;
    const ShadcnEmpty empty;
    const ShadcnTable table;
    const ShadcnScrollArea scrollArea;
    const ShadcnResizable resizable;
    const ShadcnNativeSelect nativeSelect;
    const ShadcnDatePicker datePicker;
    const ShadcnSwitch toggleSwitch;
    const ShadcnAvatar avatar;
    const ShadcnSpinner spinner;
    const ShadcnAspectRatio aspectRatio;
    const ShadcnDirection direction;
    const ShadcnCollapsible collapsible;
    const ShadcnDropdownMenu dropdownMenu;
    const ShadcnContextMenu contextMenu;
    const ShadcnMenubar menubar;
    const ShadcnToast toast;
    const ShadcnSonner sonner;
    const ShadcnHoverCard hoverCard;
    const ShadcnNavigationMenu navigationMenu;
    const ShadcnCommand command;
    const ShadcnItem item;
    const ShadcnMarker marker;
    const ShadcnBubble bubble;
    const ShadcnAttachment attachment;
    const ShadcnMessage message;
    const ShadcnMessageScroller scroller;
    const ShadcnSidebar sidebar;
    const ShadcnDataTable dataTable;
    const ShadcnChart chart;
    const ShadcnAccordion accordion;
    const ShadcnRadioGroup radioGroup;
    const ShadcnField field;
    const ShadcnCalendar calendar;
    const ShadcnCombobox combobox;
    const ShadcnInputOTP inputOtp;
    const ShadcnCarousel carousel;
    const ShadcnTypography typography;

    QCOMPARE(componentOf(label), QStringLiteral("label"));
    QCOMPARE(componentOf(badge), QStringLiteral("badge"));
    QCOMPARE(componentOf(separator), QStringLiteral("separator"));
    QCOMPARE(componentOf(progress), QStringLiteral("progress"));
    QCOMPARE(componentOf(skeleton), QStringLiteral("skeleton"));
    QCOMPARE(componentOf(alert), QStringLiteral("alert"));
    QCOMPARE(componentOf(textArea), QStringLiteral("textarea"));
    QCOMPARE(componentOf(select), QStringLiteral("select"));
    QCOMPARE(componentOf(slider), QStringLiteral("slider"));
    QCOMPARE(componentOf(checkbox), QStringLiteral("checkbox"));
    QCOMPARE(componentOf(radio), QStringLiteral("radio"));
    QCOMPARE(componentOf(tabs), QStringLiteral("tabs"));
    QCOMPARE(checkbox.property("shadcn_qt_component").toString(),
             QStringLiteral("checkbox"));
    QCOMPARE(radio.property("shadcn_qt_component").toString(),
             QStringLiteral("radio"));
    QCOMPARE(tabs.property("shadcn_qt_component").toString(),
             QStringLiteral("tabs"));

    QCOMPARE(label.objectName(), QStringLiteral("shadcn-qt-label"));
    QCOMPARE(badge.objectName(), QStringLiteral("shadcn-qt-badge"));
    QCOMPARE(separator.objectName(), QStringLiteral("shadcn-qt-separator"));
    QCOMPARE(progress.objectName(), QStringLiteral("shadcn-qt-progress"));
    QCOMPARE(skeleton.objectName(), QStringLiteral("shadcn-qt-skeleton"));
    QCOMPARE(alert.objectName(), QStringLiteral("shadcn-qt-alert"));
    QCOMPARE(textArea.objectName(), QStringLiteral("shadcn-qt-textarea"));
    QCOMPARE(select.objectName(), QStringLiteral("shadcn-qt-select"));
    QCOMPARE(slider.objectName(), QStringLiteral("shadcn-qt-slider"));
    QCOMPARE(checkbox.objectName(), QStringLiteral("shadcn-qt-checkbox"));
    QCOMPARE(radio.objectName(), QStringLiteral("shadcn-qt-radio"));
    QCOMPARE(tabs.objectName(), QStringLiteral("shadcn-qt-tabs"));
    QCOMPARE(componentOf(toggle), QStringLiteral("toggle"));
    QCOMPARE(componentOf(tabPane), QStringLiteral("tab-pane"));
    QCOMPARE(toggle.objectName(), QStringLiteral("shadcn-qt-toggle"));
    QCOMPARE(tabPane.objectName(), QStringLiteral("shadcn-qt-tab-pane"));
    QCOMPARE(componentOf(buttonGroup), QStringLiteral("button-group"));
    QCOMPARE(componentOf(toggleGroup), QStringLiteral("toggle-group"));
    QCOMPARE(componentOf(inputGroup), QStringLiteral("input-group"));
    QCOMPARE(buttonGroup.objectName(), QStringLiteral("shadcn-qt-button-group"));
    QCOMPARE(toggleGroup.objectName(), QStringLiteral("shadcn-qt-toggle-group"));
    QCOMPARE(inputGroup.objectName(), QStringLiteral("shadcn-qt-input-group"));
    QCOMPARE(componentOf(breadcrumb), QStringLiteral("breadcrumb"));
    QCOMPARE(componentOf(pagination), QStringLiteral("pagination"));
    QCOMPARE(componentOf(kbd), QStringLiteral("kbd"));
    QCOMPARE(componentOf(empty), QStringLiteral("empty"));
    QCOMPARE(componentOf(table), QStringLiteral("table"));
    QCOMPARE(componentOf(scrollArea), QStringLiteral("scroll-area"));
    QCOMPARE(componentOf(resizable), QStringLiteral("resizable"));
    QCOMPARE(componentOf(nativeSelect), QStringLiteral("native-select"));
    QCOMPARE(componentOf(datePicker), QStringLiteral("date-picker"));
    QCOMPARE(componentOf(toggleSwitch), QStringLiteral("switch"));
    QCOMPARE(componentOf(avatar), QStringLiteral("avatar"));
    QCOMPARE(componentOf(spinner), QStringLiteral("spinner"));
    QCOMPARE(componentOf(aspectRatio), QStringLiteral("aspect-ratio"));
    QCOMPARE(componentOf(direction), QStringLiteral("direction"));
    QCOMPARE(componentOf(collapsible), QStringLiteral("collapsible"));
    QCOMPARE(componentOf(dropdownMenu), QStringLiteral("dropdown-menu"));
    QCOMPARE(componentOf(contextMenu), QStringLiteral("context-menu"));
    QCOMPARE(componentOf(menubar), QStringLiteral("menubar"));
    QCOMPARE(componentOf(toast), QStringLiteral("toast"));
    QCOMPARE(componentOf(sonner), QStringLiteral("sonner"));
    QCOMPARE(componentOf(hoverCard), QStringLiteral("hover-card"));
    QCOMPARE(componentOf(navigationMenu), QStringLiteral("navigation-menu"));
    QCOMPARE(componentOf(command), QStringLiteral("command"));
    QCOMPARE(componentOf(item), QStringLiteral("item"));
    QCOMPARE(componentOf(marker), QStringLiteral("marker"));
    QCOMPARE(componentOf(bubble), QStringLiteral("bubble"));
    QCOMPARE(componentOf(attachment), QStringLiteral("attachment"));
    QCOMPARE(componentOf(message), QStringLiteral("message"));
    QCOMPARE(componentOf(scroller), QStringLiteral("message-scroller"));
    QCOMPARE(componentOf(sidebar), QStringLiteral("sidebar"));
    QCOMPARE(componentOf(dataTable), QStringLiteral("data-table"));
    QCOMPARE(componentOf(chart), QStringLiteral("chart"));
    QCOMPARE(componentOf(combobox), QStringLiteral("combobox"));
    QCOMPARE(componentOf(inputOtp), QStringLiteral("input-otp"));
    QCOMPARE(componentOf(carousel), QStringLiteral("carousel"));
    QCOMPARE(componentOf(typography), QStringLiteral("typography"));
    QCOMPARE(componentOf(accordion), QStringLiteral("accordion"));
    QCOMPARE(componentOf(radioGroup), QStringLiteral("radio-group"));
    QCOMPARE(componentOf(field), QStringLiteral("field"));
    QCOMPARE(componentOf(calendar), QStringLiteral("calendar"));
    QCOMPARE(componentOf(combobox), QStringLiteral("combobox"));
    QCOMPARE(componentOf(inputOtp), QStringLiteral("input-otp"));
    QCOMPARE(componentOf(carousel), QStringLiteral("carousel"));
    QCOMPARE(componentOf(typography), QStringLiteral("typography"));
}

void WidgetTest::labelKeepsKnownVariant()
{
    ShadcnLabel label(QStringLiteral("Lead"));
    QCOMPARE(label.variant(), QStringLiteral("default"));

    label.setVariant(QStringLiteral("muted"));
    QCOMPARE(label.variant(), QStringLiteral("muted"));
    // The style sheet selects on the dynamic property, so the C++ accessor and
    // the property must never diverge.
    QCOMPARE(label.property("variant").toString(), QStringLiteral("muted"));

    for (const QString& variant : ShadcnLabel::supportedVariants()) {
        label.setVariant(variant);
        QCOMPARE(label.variant(), variant);
    }
}

void WidgetTest::labelRejectsUnknownVariant()
{
    ShadcnLabel label(QStringLiteral("Body"));
    label.setVariant(QStringLiteral("large"));
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("unsupported variant value huge"));

    label.setVariant(QStringLiteral("huge"));
    QCOMPARE(label.variant(), QStringLiteral("large"));
    QCOMPARE(label.property("variant").toString(), QStringLiteral("large"));
}

void WidgetTest::badgeExposesVariantVocabulary()
{
    QCOMPARE(ShadcnBadge::supportedVariants(),
             QStringList({QStringLiteral("default"), QStringLiteral("secondary"),
                          QStringLiteral("outline"), QStringLiteral("destructive")}));

    ShadcnBadge badge;
    QCOMPARE(badge.text(), QStringLiteral("Badge"));
    badge.setVariant(QStringLiteral("outline"));
    QCOMPARE(badge.property("variant").toString(), QStringLiteral("outline"));
}

void WidgetTest::separatorSwitchesOrientation()
{
    ShadcnSeparator separator;
    QCOMPARE(separator.orientation(), QStringLiteral("horizontal"));
    QCOMPARE(separator.height(), 1);

    separator.setOrientation(QStringLiteral("vertical"));
    QCOMPARE(separator.orientation(), QStringLiteral("vertical"));
    QCOMPARE(separator.width(), 1);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QCOMPARE(separator.frameShape(), QFrame::Shape::VLine);
#else
    QCOMPARE(separator.frameShape(), QFrame::VLine);
#endif

    separator.setOrientation(QStringLiteral("horizontal"));
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QCOMPARE(separator.frameShape(), QFrame::Shape::HLine);
#else
    QCOMPARE(separator.frameShape(), QFrame::HLine);
#endif
    QCOMPARE(separator.height(), 1);
}

void WidgetTest::separatorRejectsUnknownOrientation()
{
    ShadcnSeparator separator;
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("unsupported orientation value diagonal"));

    separator.setOrientation(QStringLiteral("diagonal"));
    QCOMPARE(separator.orientation(), QStringLiteral("horizontal"));
}

void WidgetTest::progressMatchesThePythonShape()
{
    ShadcnProgress progress;
    QVERIFY(!progress.isTextVisible());
    QCOMPARE(progress.height(), 8);
    QCOMPARE(progress.minimum(), 0);
    QCOMPARE(progress.maximum(), 100);

    progress.setValue(40);
    QCOMPARE(progress.value(), 40);
}

void WidgetTest::skeletonPulses()
{
    ShadcnSkeleton skeleton;
    QVERIFY(skeleton.graphicsEffect() != nullptr);
    QVERIFY(qobject_cast<QGraphicsOpacityEffect*>(skeleton.graphicsEffect()) != nullptr);
    QCOMPARE(skeleton.minimumHeight(), 16);
    // The pulse starts in the constructor and loops until the widget dies.
    QVERIFY(skeleton.isPulsing());
}

void WidgetTest::alertKeepsKnownVariant()
{
    ShadcnAlert alert;
    QCOMPARE(alert.variant(), QStringLiteral("default"));

    alert.setVariant(QStringLiteral("destructive"));
    QCOMPARE(alert.property("variant").toString(), QStringLiteral("destructive"));
}

void WidgetTest::textAreaTogglesInvalid()
{
    ShadcnTextArea textArea;
    QVERIFY(!textArea.isInvalid());
    QCOMPARE(textArea.minimumHeight(), 60);
    // The style sheet selects ``[invalid="true"]``, so the declared property has
    // to report the same value as the accessor.
    QCOMPARE(textArea.property("invalid").toBool(), false);

    textArea.setInvalid(true);
    QVERIFY(textArea.isInvalid());
    QCOMPARE(textArea.property("invalid").toBool(), true);

    textArea.setInvalid(false);
    QVERIFY(!textArea.isInvalid());
}

void WidgetTest::selectMarksItself()
{
    ShadcnSelect select;
    select.addItems({QStringLiteral("Zinc"), QStringLiteral("Blue")});
    QCOMPARE(select.count(), 2);
    QCOMPARE(select.currentText(), QStringLiteral("Zinc"));
    select.setCurrentIndex(1);
    QCOMPARE(select.currentText(), QStringLiteral("Blue"));
}

void WidgetTest::sliderMatchesThePythonShape()
{
    ShadcnSlider slider;
    QCOMPARE(slider.orientation(), Qt::Horizontal);
    QCOMPARE(slider.minimumHeight(), 20);
    QCOMPARE(slider.minimum(), 0);
    // QSlider starts with a 0..99 range, and the Python widget keeps it.
    QCOMPARE(slider.maximum(), 99);

    slider.setValue(40);
    QCOMPARE(slider.value(), 40);
}

void WidgetTest::checkboxKeepsItsCheckedState()
{
    ShadcnCheckbox checkbox(QStringLiteral("Accept terms"));
    QCOMPARE(checkbox.text(), QStringLiteral("Accept terms"));
    QVERIFY(!checkbox.isChecked());
    QVERIFY(checkbox.isCheckable());

    checkbox.setChecked(true);
    QVERIFY(checkbox.isChecked());
    QVERIFY(checkbox.isTristate() == false);
}

void WidgetTest::radioButtonGroupsExclusively()
{
    QWidget host;
    auto* first = new ShadcnRadioButton(QStringLiteral("First"), &host);
    auto* second = new ShadcnRadioButton(QStringLiteral("Second"), &host);
    QCOMPARE(componentOf(*first), QStringLiteral("radio"));
    QCOMPARE(componentOf(*second), QStringLiteral("radio"));

    first->setChecked(true);
    QVERIFY(first->isChecked());
    QVERIFY(!second->isChecked());
}

void WidgetTest::tabsTagTheirPages()
{
    ShadcnTabs tabs;
    auto* page = new QWidget;
    QCOMPARE(tabs.addTab(page, QStringLiteral("Account")), 0);
    QCOMPARE(tabs.count(), 1);
    QCOMPARE(tabs.tabText(0), QStringLiteral("Account"));
    QCOMPARE(tabs.currentIndex(), 0);
    QVERIFY(tabs.widget(0) == page);
}

void WidgetTest::toggleKeepsItsChoices()
{
    ShadcnToggle toggle(QStringLiteral("Bold"));
    QCOMPARE(toggle.variant(), QStringLiteral("default"));
    QCOMPARE(toggle.shadcnSize(), QStringLiteral("default"));
    QVERIFY(toggle.isCheckable());
    QCOMPARE(toggle.height(), 36);

    toggle.setVariant(QStringLiteral("outline"));
    QCOMPARE(toggle.variant(), QStringLiteral("outline"));
    QCOMPARE(toggle.property("variant").toString(), QStringLiteral("outline"));

    toggle.setShadcnSize(QStringLiteral("sm"));
    QCOMPARE(toggle.height(), 32);
    toggle.setShadcnSize(QStringLiteral("lg"));
    QCOMPARE(toggle.height(), 40);

    // An unknown size keeps the previous value, exactly like the Python setter.
    toggle.setShadcnSize(QStringLiteral("giant"));
    QCOMPARE(toggle.shadcnSize(), QStringLiteral("lg"));
    QCOMPARE(toggle.height(), 40);
}

void WidgetTest::tabPaneUsesDocumentMode()
{
    ShadcnTabPane pane;
    QVERIFY(pane.documentMode());
    QCOMPARE(pane.count(), 0);
    QCOMPARE(pane.addTab(new QWidget, QStringLiteral("Design")), 0);
    QCOMPARE(pane.tabText(0), QStringLiteral("Design"));
}

void WidgetTest::buttonGroupStampsPositions()
{
    ShadcnButtonGroup group;
    auto* first = new ShadcnPushButton(QStringLiteral("Day"));
    auto* second = new ShadcnPushButton(QStringLiteral("Week"));
    auto* third = new ShadcnPushButton(QStringLiteral("Month"));
    group.addButton(first);
    group.addButton(second);
    group.addButton(third);

    QCOMPARE(group.buttons().size(), 3);
    QCOMPARE(first->property("groupPosition").toString(), QStringLiteral("first"));
    QCOMPARE(second->property("groupPosition").toString(), QStringLiteral("middle"));
    QCOMPARE(third->property("groupPosition").toString(), QStringLiteral("last"));

    // Dropping back to one button gives it all four corners again.
    group.clearButtons();
    auto* solo = new ShadcnPushButton(QStringLiteral("Only"));
    group.addButton(solo);
    QCOMPARE(solo->property("groupPosition").toString(), QStringLiteral("only"));
}

void WidgetTest::toggleGroupEmitsTheSelectedValue()
{
    ShadcnToggleGroup group;
    group.addItem(QStringLiteral("left"), QStringLiteral("Left"));
    group.addItem(QStringLiteral("center"), QStringLiteral("Center"));
    group.addItem(QStringLiteral("right"), QStringLiteral("Right"));

    QSignalSpy spy(&group, &ShadcnToggleGroup::valueChanged);
    QVERIFY(group.value().isEmpty());

    group.setValue(QStringLiteral("center"));
    QCOMPARE(group.value(), QStringLiteral("center"));
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.first().first().toString(), QStringLiteral("center"));

    // The group is exclusive by default, so selecting another segment clears it.
    group.setValue(QStringLiteral("right"));
    QCOMPARE(group.value(), QStringLiteral("right"));
    QCOMPARE(group.findChildren<ShadcnToggle*>().size(), 3);
    QCOMPARE(group.exclusive(), true);
    group.setExclusive(false);
    QCOMPARE(group.exclusive(), false);
}

void WidgetTest::inputGroupWrapsALineEdit()
{
    ShadcnInputGroup group;
    group.setPrefix(QStringLiteral("https://"));
    group.setSuffix(QStringLiteral(".dev"));
    group.input()->setText(QStringLiteral("shadcn"));

    QCOMPARE(group.prefix(), QStringLiteral("https://"));
    QCOMPARE(group.suffix(), QStringLiteral(".dev"));
    QCOMPARE(group.input()->text(), QStringLiteral("shadcn"));
    QCOMPARE(group.prefixLabel()->variant(), QStringLiteral("muted"));
    QCOMPARE(group.height(), 36);

    QEvent focusIn(QEvent::FocusIn);
    QApplication::sendEvent(group.input(), &focusIn);
    QCOMPARE(group.property("focused").toBool(), true);
    QEvent focusOut(QEvent::FocusOut);
    QApplication::sendEvent(group.input(), &focusOut);
    QCOMPARE(group.property("focused").toBool(), false);
}

void WidgetTest::breadcrumbEmitsTheClickedValue()
{
    ShadcnBreadcrumb crumb;
    crumb.setTexts({QStringLiteral("Home"), QStringLiteral("Library"),
                    QStringLiteral("Data")});
    QCOMPARE(crumb.count(), 3);
    QCOMPARE(crumb.separator(), QStringLiteral("/"));

    // Three crumbs plus two separators.
    QCOMPARE(crumb.findChildren<ShadcnPushButton*>().size(), 3);
    QCOMPARE(crumb.findChildren<ShadcnLabel*>().size(), 2);

    QSignalSpy spy(&crumb, &ShadcnBreadcrumb::activated);
    auto* data = crumb.findChildren<ShadcnPushButton*>().last();
    data->click();
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.first().first().toString(), QStringLiteral("Data"));

    crumb.setSeparator(QStringLiteral(">"));
    QCOMPARE(crumb.separator(), QStringLiteral(">"));
    // The rebuilt separators are recycled through deleteLater, so flush the
    // queue before counting what is left.
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QCOMPARE(crumb.findChildren<ShadcnLabel*>().size(), 2);
    QCOMPARE(crumb.count(), 3);
}

void WidgetTest::paginationClampsToItsRange()
{
    ShadcnPagination pager;
    pager.setPageCount(3);
    QCOMPARE(pager.page(), 1);
    QCOMPARE(pager.pageCount(), 3);
    QCOMPARE(pager.pageLabel()->text(), QStringLiteral("1 / 3"));
    QVERIFY(!pager.previousButton()->isEnabled());
    QVERIFY(pager.nextButton()->isEnabled());

    QSignalSpy spy(&pager, &ShadcnPagination::pageChanged);
    pager.next();
    QCOMPARE(pager.page(), 2);
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.first().first().toInt(), 2);
    QVERIFY(pager.previousButton()->isEnabled());

    // Walking past the end keeps the last page and stays quiet.
    pager.next();
    pager.next();
    QCOMPARE(pager.page(), 3);
    QCOMPARE(spy.count(), 2);
    QVERIFY(!pager.nextButton()->isEnabled());

    pager.setPage(9);
    QCOMPARE(pager.page(), 3);
    pager.setPage(0);
    QCOMPARE(pager.page(), 1);
}

void WidgetTest::kbdAndEmptyCarryTheirDefaults()
{
    ShadcnKbd kbd;
    QCOMPARE(kbd.text(), QStringLiteral("Ctrl+K"));
    QCOMPARE(kbd.alignment(), Qt::AlignCenter);

    ShadcnEmpty empty;
    QCOMPARE(empty.title(), QStringLiteral("No results"));
    QCOMPARE(empty.description(), QStringLiteral("There is nothing here yet."));
    QCOMPARE(empty.titleLabel()->variant(), QStringLiteral("large"));
    QCOMPARE(empty.descriptionLabel()->variant(), QStringLiteral("muted"));

    empty.setTitle(QStringLiteral("Nothing yet"));
    QCOMPARE(empty.title(), QStringLiteral("Nothing yet"));
    QCOMPARE(empty.property("title").toString(), QStringLiteral("Nothing yet"));
    auto* action = new ShadcnPushButton(QStringLiteral("Create"));
    empty.setAction(action);
    QCOMPARE(action->parentWidget()->parentWidget(), &empty);
    empty.setDescription(QStringLiteral("Add the first row."));
    QCOMPARE(empty.description(), QStringLiteral("Add the first row."));
}

void WidgetTest::tableAndScrollAreaUseTheirChrome()
{
    ShadcnTable table;
    QCOMPARE(table.showGrid(), false);
    QCOMPARE(table.alternatingRowColors(), false);
    QVERIFY(!table.verticalHeader()->isVisible());
    QCOMPARE(table.verticalHeader()->defaultSectionSize(), 40);
    QCOMPARE(table.horizontalHeader()->height(), 40);
    table.setRowCount(2);
    table.setColumnCount(2);
    table.setItem(0, 0, new QTableWidgetItem(QStringLiteral("Sam")));
    QCOMPARE(table.item(0, 0)->text(), QStringLiteral("Sam"));

    ShadcnScrollArea area;
    QVERIFY(area.widgetResizable());
    QCOMPARE(area.frameShape(), QFrame::NoFrame);

    ShadcnResizable splitter;
    QCOMPARE(splitter.orientation(), Qt::Horizontal);
    QCOMPARE(splitter.childrenCollapsible(), false);
    splitter.addWidget(new QWidget);
    splitter.addWidget(new QWidget);
    QCOMPARE(splitter.count(), 2);
}

void WidgetTest::nativeSelectAndDatePickerKeepTheirHeight()
{
    ShadcnNativeSelect select;
    QCOMPARE(select.height(), 36);
    select.addItems({QStringLiteral("Day"), QStringLiteral("Week")});
    QCOMPARE(select.count(), 2);
    QCOMPARE(select.currentText(), QStringLiteral("Day"));

    ShadcnDatePicker picker;
    QVERIFY(picker.calendarPopup());
    QCOMPARE(picker.height(), 36);
    QCOMPARE(picker.date(), QDate::currentDate());
    picker.setDate(QDate(2026, 8, 15));
    QCOMPARE(picker.date(), QDate(2026, 8, 15));
}

void WidgetTest::switchAnimatesItsThumb()
{
    ShadcnSwitch toggle(QStringLiteral("Airplane mode"));
    QCOMPARE(toggle.isChecked(), false);
    QVERIFY(toggle.sizeHint().width() > 36);

    QSignalSpy spy(&toggle, &QCheckBox::toggled);
    toggle.setChecked(true);
    QCOMPARE(spy.count(), 1);
    QVERIFY(toggle.isChecked());

    // The thumb animates, so a repaint straight after the toggle must not throw
    // and must still produce pixels.
    const QImage image = toggle.grab().toImage();
    QVERIFY(!image.isNull());
    QVERIFY(toggle.isChecked());
}

void WidgetTest::avatarFallsBackToItsInitials()
{
    ShadcnAvatar avatar(QStringLiteral("LJ"));
    QCOMPARE(avatar.fallback(), QStringLiteral("LJ"));
    QCOMPARE(avatar.avatarSize(), 40);
    QCOMPARE(avatar.size(), QSize(40, 40));
    QCOMPARE(avatar.text(), QStringLiteral("LJ"));

    avatar.setAvatarSize(64);
    QCOMPARE(avatar.size(), QSize(64, 64));
    avatar.setAvatarSize(4);
    QCOMPARE(avatar.avatarSize(), 16);

    // A missing file keeps the initials and reports the failure.
    QCOMPARE(avatar.setImage(QStringLiteral("missing-avatar.png")), false);
    QCOMPARE(avatar.text(), QStringLiteral("LJ"));

    // Feed a pixmap directly: the sandboxed Qt build ships no image plugins, so
    // a file round trip would test the plugin loader instead of the widget.
    QImage source(8, 8, QImage::Format_ARGB32);
    source.fill(QColor(24, 24, 27));
    QCOMPARE(avatar.setImage(QPixmap::fromImage(source)), true);
    QVERIFY(avatar.text().isEmpty());
    QCOMPARE(avatar.setImage(QPixmap()), false);
    QCOMPARE(avatar.text(), QStringLiteral("LJ"));

    avatar.setFallback(QStringLiteral("QQ"));
    QCOMPARE(avatar.fallback(), QStringLiteral("QQ"));
    QVERIFY(!avatar.grab().toImage().isNull());
}

void WidgetTest::spinnerKeepsItsIndeterminateRange()
{
    ShadcnSpinner spinner;
    QCOMPARE(spinner.minimum(), 0);
    QCOMPARE(spinner.maximum(), 0);
    QCOMPARE(spinner.size(), QSize(16, 16));
    QCOMPARE(spinner.isTextVisible(), false);
    QVERIFY(!spinner.grab().toImage().isNull());
}

void WidgetTest::aspectRatioDerivesHeightFromWidth()
{
    ShadcnAspectRatio ratio(nullptr);
    QCOMPARE(ratio.ratio(), 16.0 / 9.0);
    QVERIFY(ratio.hasHeightForWidth());
    QCOMPARE(ratio.heightForWidth(320), 180);

    ratio.setRatio(2.0);
    QCOMPARE(ratio.ratio(), 2.0);
    QCOMPARE(ratio.heightForWidth(200), 100);

    // An invalid ratio keeps the previous value instead of dividing by zero.
    ratio.setRatio(0.0);
    QCOMPARE(ratio.ratio(), 2.0);

    // resizeEvent only reaches a visible widget, which is how the container is
    // used anyway.
    ratio.show();
    ratio.resize(200, 50);
    QCoreApplication::processEvents();
    QCOMPARE(ratio.height(), 100);
    ratio.hide();
}

void WidgetTest::directionFlipsTheLayout()
{
    ShadcnDirection direction;
    QCOMPARE(direction.direction(), QStringLiteral("ltr"));
    QCOMPARE(direction.layoutDirection(), Qt::LeftToRight);

    direction.setDirection(QStringLiteral("rtl"));
    QCOMPARE(direction.direction(), QStringLiteral("rtl"));
    QCOMPARE(direction.layoutDirection(), Qt::RightToLeft);

    direction.setDirection(QStringLiteral("sideways"));
    QCOMPARE(direction.direction(), QStringLiteral("rtl"));

    ShadcnPushButton button(QStringLiteral("Save"));
    direction.addWidget(&button);
    QCOMPARE(button.parentWidget(), direction.contentLayout()->parentWidget());
}

void WidgetTest::collapsibleTogglesItsContent()
{
    ShadcnCollapsible section(QStringLiteral("Filters"));
    QCOMPARE(section.title(), QStringLiteral("Filters"));
    QCOMPARE(section.isExpanded(), true);
    QCOMPARE(section.trigger()->text(), QStringLiteral("Filters"));
    QCOMPARE(section.trigger()->isChecked(), true);
    QCOMPARE(section.trigger()->accessibleName(), QStringLiteral("Filters: expanded"));

    QSignalSpy spy(&section, &ShadcnCollapsible::expandedChanged);
    section.setExpanded(false);
    QCOMPARE(section.isExpanded(), false);
    QCOMPARE(section.content()->isVisible(), false);
    QCOMPARE(section.trigger()->accessibleName(), QStringLiteral("Filters: collapsed"));
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.takeFirst().at(0).toBool(), false);

    section.trigger()->click();
    QCOMPARE(section.isExpanded(), true);
    QCOMPARE(spy.count(), 1);

    section.setTitle(QStringLiteral("Advanced"));
    QCOMPARE(section.trigger()->text(), QStringLiteral("Advanced"));
}

void WidgetTest::accordionKeepsOneSectionOpen()
{
    ShadcnAccordion accordion;
    QCOMPARE(accordion.count(), 0);
    QCOMPARE(accordion.isExclusive(), true);

    ShadcnLabel first(QStringLiteral("First body"));
    ShadcnLabel second(QStringLiteral("Second body"));
    ShadcnCollapsible* one = accordion.addItem(&first, QStringLiteral("First"));
    ShadcnCollapsible* two = accordion.addItem(&second, QStringLiteral("Second"));

    QCOMPARE(accordion.count(), 2);
    QCOMPARE(accordion.accessibleDescription(), QStringLiteral("2 sections"));
    QCOMPARE(one->isExpanded(), true);
    QCOMPARE(two->isExpanded(), false);
    QCOMPARE(accordion.currentIndex(), 0);

    QSignalSpy spy(&accordion, &ShadcnAccordion::currentChanged);
    two->setExpanded(true);
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.takeFirst().at(0).toInt(), 1);
    QCOMPARE(one->isExpanded(), false);
    QCOMPARE(accordion.currentIndex(), 1);

    accordion.setExclusive(false);
    one->setExpanded(true);
    QCOMPARE(one->isExpanded(), true);
    QCOMPARE(two->isExpanded(), true);

    accordion.setCurrentIndex(0);
    QCOMPARE(accordion.currentIndex(), 0);
    QCOMPARE(one->trigger()->accessibleName(), QStringLiteral("First: expanded"));
}

void WidgetTest::radioGroupReportsTheSelectedValue()
{
    ShadcnRadioGroup group;
    QCOMPARE(group.count(), 0);
    QCOMPARE(group.value(), QString());

    group.addOption(QStringLiteral("starter"), QStringLiteral("Starter"));
    group.addOption(QStringLiteral("growth"));
    QCOMPARE(group.count(), 2);

    QSignalSpy spy(&group, &ShadcnRadioGroup::valueChanged);
    group.setValue(QStringLiteral("growth"));
    QCOMPARE(group.value(), QStringLiteral("growth"));
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.takeFirst().at(0).toString(), QStringLiteral("growth"));

    group.setValue(QStringLiteral("missing"));
    QCOMPARE(group.value(), QStringLiteral("growth"));
}

void WidgetTest::fieldShowsRequiredMarkerAndError()
{
    ShadcnField field(nullptr, QStringLiteral("Email"), QStringLiteral("Work address"));
    QCOMPARE(componentOf(field), QStringLiteral("field"));
    QCOMPARE(field.label(), QStringLiteral("Email"));
    QCOMPARE(field.description(), QStringLiteral("Work address"));
    QCOMPARE(field.isRequired(), false);
    QCOMPARE(field.error(), QString());
    QCOMPARE(field.labelWidget()->text(), QStringLiteral("Email"));

    field.setRequired(true);
    QCOMPARE(field.label(), QStringLiteral("Email *"));
    QCOMPARE(field.labelWidget()->text(), QStringLiteral("Email *"));

    field.setLabel(QStringLiteral("Backup email"));
    QCOMPARE(field.labelWidget()->text(), QStringLiteral("Backup email *"));

    field.setError(QStringLiteral("Required"));
    QCOMPARE(field.error(), QStringLiteral("Required"));

    ShadcnInput input;
    field.setControl(&input);
    QCOMPARE(input.parentWidget() != nullptr, true);
}

void WidgetTest::calendarUsesTheQuietChrome()
{
    ShadcnCalendar calendar;
    QCOMPARE(componentOf(calendar), QStringLiteral("calendar"));
    QCOMPARE(calendar.isGridVisible(), false);
}

void WidgetTest::dialogFramesItsContent()
{
    ShadcnDialog dialog(nullptr, QStringLiteral("Rename"), QStringLiteral("Pick a new name."));
    QCOMPARE(componentOf(dialog), QStringLiteral("dialog"));
    QCOMPARE(dialog.title(), QStringLiteral("Rename"));
    QCOMPARE(dialog.description(), QStringLiteral("Pick a new name."));
    QCOMPARE(dialog.minimumWidth(), 360);
    QCOMPARE(dialog.isModal(), true);
    QVERIFY(dialog.windowFlags().testFlag(Qt::FramelessWindowHint));
    QCOMPARE(dialog.closeButton()->accessibleName(), QStringLiteral("Close"));
    QCOMPARE(dialog.footerLayout()->count(), 1); // the trailing stretch

    auto* body = new ShadcnLabel(QStringLiteral("Body"));
    dialog.addWidget(body);
    QCOMPARE(dialog.contentLayout()->count(), 1);

    auto* action = new ShadcnPushButton(QStringLiteral("Save"));
    dialog.addAction(action);
    QCOMPARE(dialog.footerLayout()->count(), 2);

    dialog.setTitle(QStringLiteral("Duplicate"));
    QCOMPARE(dialog.title(), QStringLiteral("Duplicate"));
    QCOMPARE(dialog.windowTitle(), QStringLiteral("Duplicate"));

    // An empty description hides the line instead of leaving a gap.
    dialog.setDescription(QString());
    QCOMPARE(dialog.description(), QString());
    auto* description = dialog.findChild<ShadcnLabel*>(QStringLiteral("shadcn-qt-dialog-description"));
    QVERIFY(description != nullptr);
    QCOMPARE(description->isVisible(), false);
}

void WidgetTest::alertDialogReportsItsChoice()
{
    ShadcnAlertDialog dialog;
    QCOMPARE(componentOf(dialog), QStringLiteral("alert-dialog"));
    QCOMPARE(dialog.closeButton()->isHidden(), true);
    QCOMPARE(dialog.confirmButton()->variant(), QStringLiteral("destructive"));
    QCOMPARE(dialog.cancelButton()->variant(), QStringLiteral("outline"));

    QSignalSpy confirmed(&dialog, &ShadcnAlertDialog::confirmed);
    QSignalSpy cancelled(&dialog, &ShadcnAlertDialog::cancelled);

    dialog.confirmButton()->click();
    QCOMPARE(confirmed.count(), 1);
    QCOMPARE(cancelled.count(), 0);

    dialog.cancelButton()->click();
    QCOMPARE(cancelled.count(), 1);
    QCOMPARE(dialog.result(), int(QDialog::Rejected));
}

void WidgetTest::sheetAnchorsItselfToTheParent()
{
    QWidget host;
    host.resize(1000, 600);
    host.show();

    ShadcnSheet sheet(&host);
    QCOMPARE(componentOf(sheet), QStringLiteral("sheet"));
    QCOMPARE(sheet.side(), QStringLiteral("right"));

    // The window manager may place the host anywhere, so the sheet geometry is
    // checked relative to the host origin.
    const QPoint origin = host.mapToGlobal(QPoint(0, 0));
    const QRect right = sheet.geometryFor(&host);
    QCOMPARE(right.width(), 380); // 38% of 1000
    QCOMPARE(right.height(), 600);
    QCOMPARE(right.x(), origin.x() + 1000 - 380);

    sheet.setSide(QStringLiteral("left"));
    QCOMPARE(sheet.geometryFor(&host).x(), origin.x());

    sheet.setSide(QStringLiteral("bottom"));
    QCOMPARE(sheet.geometryFor(&host).height(), 240); // 40% of 600

    sheet.setSide(QStringLiteral("top"));
    QCOMPARE(sheet.geometryFor(&host).y(), origin.y());

    sheet.setSide(QStringLiteral("sideways"));
    QCOMPARE(sheet.side(), QStringLiteral("top"));

    ShadcnDrawer drawer(&host);
    QCOMPARE(componentOf(drawer), QStringLiteral("drawer"));
    QCOMPARE(drawer.side(), QStringLiteral("bottom"));
    QCOMPARE(drawer.geometryFor(&host).y(), origin.y() + 600 - 240);
}

void WidgetTest::popoverAndTooltipAnchorBelowTheirTarget()
{
    QWidget host;
    host.resize(400, 300);
    host.show();
    auto* anchor = new ShadcnPushButton(QStringLiteral("Open"), &host);
    anchor->setGeometry(20, 30, 120, 32);

    ShadcnPopover popover(&host);
    QCOMPARE(componentOf(popover), QStringLiteral("popover"));
    QCOMPARE(popover.minimumWidth(), 288);
    QCOMPARE(popover.contentLayout()->count(), 0);
    popover.addWidget(new ShadcnLabel(QStringLiteral("Body")));
    QCOMPARE(popover.contentLayout()->count(), 1);
    QCOMPARE(popover.positionFor(anchor), anchor->mapToGlobal(QPoint(0, 32 + 6)));

    ShadcnTooltip tooltip(QStringLiteral("Saves the form"), &host);
    QCOMPARE(componentOf(tooltip), QStringLiteral("tooltip"));
    QCOMPARE(tooltip.text(), QStringLiteral("Saves the form"));
    QCOMPARE(tooltip.positionFor(anchor), anchor->mapToGlobal(QPoint(0, 32 + 4)));

    tooltip.attachTo(anchor);
    QCOMPARE(anchor->toolTip(), QStringLiteral("Saves the form"));
}

void WidgetTest::comboboxKeepsItsEditableChrome()
{
    ShadcnCombobox combobox;
    QCOMPARE(componentOf(combobox), QStringLiteral("combobox"));
    QCOMPARE(combobox.isEditable(), true);
    QCOMPARE(combobox.insertPolicy(), QComboBox::NoInsert);
    QCOMPARE(combobox.height(), 36);
    QCOMPARE(combobox.count(), 0);

    combobox.setOptions({QStringLiteral("Apple"), QStringLiteral("Pear")});
    QCOMPARE(combobox.count(), 2);
    QCOMPARE(combobox.itemText(1), QStringLiteral("Pear"));

    combobox.setOptions({QStringLiteral("Plum")});
    QCOMPARE(combobox.count(), 1);
    QCOMPARE(combobox.itemText(0), QStringLiteral("Plum"));
}

void WidgetTest::inputOtpAdvancesThroughItsSlots()
{
    ShadcnInputOTP otp(nullptr, 4);
    QCOMPARE(componentOf(otp), QStringLiteral("input-otp"));
    QCOMPARE(otp.length(), 4);
    QCOMPARE(otp.accessibleName(), QStringLiteral("One-time code"));
    QVERIFY(otp.slot(0) != nullptr);
    QCOMPARE(otp.slot(0)->accessibleName(), QStringLiteral("Digit 1 of 4"));
    QCOMPARE(otp.slot(3)->size(), QSize(36, 36));
    QCOMPARE(otp.slot(4), nullptr);

    QSignalSpy spies(&otp, &ShadcnInputOTP::textChanged);
    QSignalSpy completed(&otp, &ShadcnInputOTP::complete);

    otp.setText(QStringLiteral("12"));
    QCOMPARE(otp.text(), QStringLiteral("12  "));
    QCOMPARE(spies.count(), 0); // programmatic fills stay quiet

    QTest::keyClicks(otp.slot(2), QStringLiteral("3"));
    QCOMPARE(otp.slot(2)->text(), QStringLiteral("3"));
    QCOMPARE(spies.count(), 1);
    QCOMPARE(completed.count(), 0);

    otp.insertText(3, QStringLiteral("45"));
    QCOMPARE(otp.text(), QStringLiteral("1234"));
    QCOMPARE(completed.count(), 1);
    QCOMPARE(completed.takeFirst().at(0).toString(), QStringLiteral("1234"));

    otp.slot(1)->clear();
    otp.focusPreviousSlot(2);
    QCOMPARE(otp.slot(1)->text(), QString());

    otp.clear();
    QCOMPARE(otp.text(), QStringLiteral("    "));
    QCOMPARE(otp.length(), 4);
}

void WidgetTest::carouselStepsThroughItsSlides()
{
    ShadcnCarousel carousel;
    QCOMPARE(componentOf(carousel), QStringLiteral("carousel"));
    QCOMPARE(carousel.accessibleName(), QStringLiteral("Carousel"));
    QCOMPARE(carousel.accessibleDescription(), QStringLiteral("No slides"));
    QCOMPARE(carousel.count(), 0);

    carousel.addWidget(new ShadcnLabel(QStringLiteral("One")));
    carousel.addWidget(new ShadcnLabel(QStringLiteral("Two")));
    carousel.addWidget(new ShadcnLabel(QStringLiteral("Three")));
    QCOMPARE(carousel.count(), 3);
    QCOMPARE(carousel.currentIndex(), 0);
    QCOMPARE(carousel.accessibleDescription(), QStringLiteral("Slide 1 of 3"));
    QCOMPARE(carousel.previousButton()->accessibleName(), QStringLiteral("Previous slide"));

    carousel.next();
    QCOMPARE(carousel.currentIndex(), 1);
    carousel.previous();
    QCOMPARE(carousel.currentIndex(), 0);
    QCOMPARE(carousel.previousButton()->isEnabled(), false);
    QCOMPARE(carousel.nextButton()->isEnabled(), true);

    carousel.setCurrentIndex(9);
    QCOMPARE(carousel.currentIndex(), 2);
    QCOMPARE(carousel.nextButton()->isEnabled(), false);

    QKeyEvent home(QEvent::KeyPress, Qt::Key_Home, Qt::NoModifier);
    QApplication::sendEvent(&carousel, &home);
    QCOMPARE(carousel.currentIndex(), 0);

    QKeyEvent right(QEvent::KeyPress, Qt::Key_Right, Qt::NoModifier);
    QApplication::sendEvent(&carousel, &right);
    QCOMPARE(carousel.currentIndex(), 1);
}

void WidgetTest::typographyCoversItsLevels()
{
    ShadcnTypography typography;
    QCOMPARE(componentOf(typography), QStringLiteral("typography"));
    QCOMPARE(typography.level(), QStringLiteral("p"));
    QCOMPARE(typography.wordWrap(), true);
    QCOMPARE(ShadcnTypography::supportedLevels().size(), 11);

    typography.setLevel(QStringLiteral("h1"));
    QCOMPARE(typography.level(), QStringLiteral("h1"));

    typography.setLevel(QStringLiteral("poster"));
    QCOMPARE(typography.level(), QStringLiteral("h1"));
}

void WidgetTest::dropdownMenuCollectsItsActions()
{
    ShadcnDropdownMenu menu;
    QCOMPARE(menu.title(), QStringLiteral("Menu"));
    QVERIFY(menu.actions().isEmpty());

    QAction* first = menu.addItem(QStringLiteral("Rename"));
    QSignalSpy spy(&menu, &QMenu::triggered);
    menu.addItem(QStringLiteral("Delete"));
    QCOMPARE(menu.actions().size(), 2);
    QCOMPARE(menu.actions().at(0)->text(), QStringLiteral("Rename"));

    first->trigger();
    QCOMPARE(spy.count(), 1);

    QWidget anchor;
    anchor.resize(120, 40);
    const QPoint expected = anchor.mapToGlobal(QPoint(0, anchor.height()));
    QCOMPARE(menu.positionFor(&anchor), expected);
}

void WidgetTest::contextMenuAttachesToAWidget()
{
    QWidget host;
    ShadcnContextMenu menu;
    QCOMPARE(menu.title(), QStringLiteral("Context menu"));

    menu.attachTo(&host);
    QCOMPARE(host.contextMenuPolicy(), Qt::CustomContextMenu);
    menu.addItem(QStringLiteral("Copy"));

    const QPoint local(4, 6);
    QCOMPARE(menu.positionFor(&host, local), host.mapToGlobal(local));
}

void WidgetTest::menubarGroupsItsMenus()
{
    ShadcnMenubar bar;
    QMenu* file = bar.addMenu(QStringLiteral("File"));
    QVERIFY(file != nullptr);
    QCOMPARE(file->property("shadcn_qt_component").toString(), QStringLiteral("dropdown-menu"));
    QCOMPARE(bar.actions().size(), 1);

    QAction* saved = bar.addItem(QStringLiteral("File"), QStringLiteral("Save"));
    QVERIFY(saved != nullptr);
    QCOMPARE(file->actions().size(), 1);
    QCOMPARE(file->actions().at(0)->text(), QStringLiteral("Save"));
    QCOMPARE(bar.actions().size(), 1);
}

void WidgetTest::toastCarriesItsVariantAndCloses()
{
    ShadcnToast toast(nullptr, QStringLiteral("Saved"), QStringLiteral("All good"), 0);
    QCOMPARE(toast.title(), QStringLiteral("Saved"));
    QCOMPARE(toast.description(), QStringLiteral("All good"));
    QCOMPARE(toast.variant(), QStringLiteral("default"));
    QCOMPARE(toast.durationMs(), 0);
    QVERIFY(toast.minimumWidth() >= 320);
    QCOMPARE(toast.closeButton()->accessibleName(), QStringLiteral("Close"));
    QCOMPARE(ShadcnToast::supportedVariants().size(), 4);

    toast.setVariant(QStringLiteral("nope"));
    QCOMPARE(toast.variant(), QStringLiteral("default"));

    toast.setVariant(QStringLiteral("success"));
    QCOMPARE(toast.property("variant").toString(), QStringLiteral("success"));

    toast.setDescription(QString());
    QCOMPARE(toast.descriptionLabel()->isVisibleTo(&toast), false);

    QSignalSpy spy(&toast, &ShadcnToast::closed);
    toast.show();
    toast.closeToast();
    QTRY_COMPARE(spy.count(), 1);
    QCOMPARE(toast.isVisible(), false);
    QCOMPARE(toast.isClosing(), true);
}

void WidgetTest::sonnerStacksItsToasts()
{
    ShadcnSonner sonner;
    QCOMPARE(sonner.contentLayout()->count(), 1); // the trailing stretch

    ShadcnToast* first = sonner.toast(QStringLiteral("Saved"), QStringLiteral("All good"), QStringLiteral("success"), 0);
    QVERIFY(first != nullptr);
    QCOMPARE(first->variant(), QStringLiteral("success"));
    QCOMPARE(sonner.findChildren<ShadcnToast*>().size(), 1);
    QCOMPARE(sonner.contentLayout()->count(), 2);

    ShadcnToast* second = sonner.toast(QStringLiteral("Failed"), QString(), QStringLiteral("destructive"), 0);
    QCOMPARE(sonner.findChildren<ShadcnToast*>().size(), 2);
    QCOMPARE(sonner.contentLayout()->count(), 3);
    QVERIFY(second != first);

    QSignalSpy spy(second, &ShadcnToast::closed);
    second->closeToast();
    QTRY_COMPARE(spy.count(), 1);
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QCOMPARE(sonner.findChildren<ShadcnToast*>().size(), 1);
}

void WidgetTest::hoverCardAttachesToItsAnchor()
{
    QWidget host;
    host.resize(160, 40);
    ShadcnHoverCard card;
    QCOMPARE(card.anchor(), nullptr);

    card.attachTo(&host);
    QCOMPARE(card.anchor(), &host);

    QWidget other;
    card.attachTo(&other);
    QCOMPARE(card.anchor(), &other);

    card.showAt(&other);
    // The popup can be nudged by a couple of pixels to stay on screen, so the
    // placement is compared with a small tolerance.
    const QPoint expected = card.positionFor(&other);
    const QPoint actual = card.pos();
    QVERIFY((expected - actual).manhattanLength() <= 8);
    QVERIFY(card.isVisible());
    card.hide();
}

void WidgetTest::navigationMenuReportsItsChoice()
{
    ShadcnNavigationMenu menu;
    QSignalSpy spy(&menu, &ShadcnNavigationMenu::activated);

    ShadcnPushButton* first = menu.addItem(QStringLiteral("Overview"));
    QVERIFY(first != nullptr);
    QCOMPARE(first->variant(), QStringLiteral("ghost"));
    QCOMPARE(first->shadcnSize(), QStringLiteral("sm"));
    menu.addItem(QStringLiteral("Settings"), QStringLiteral("settings"));
    QCOMPARE(menu.items().size(), 2);

    first->click();
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.takeFirst().at(0).toString(), QStringLiteral("Overview"));

    menu.items().at(1)->click();
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.takeFirst().at(0).toString(), QStringLiteral("settings"));
}

void WidgetTest::commandFiltersAndActivates()
{
    ShadcnCommand command;
    QCOMPARE(command.searchInput()->accessibleName(), QStringLiteral("Command search"));
    QCOMPARE(command.listWidget()->accessibleName(), QStringLiteral("Command results"));
    QCOMPARE(command.accessibleName(), QStringLiteral("Command menu"));

    command.setItems(QStringList({QStringLiteral("Copy"), QStringLiteral("Paste")}));
    command.addItem(QStringLiteral("Delete selection"), QStringLiteral("delete"));
    QCOMPARE(command.listWidget()->count(), 3);

    QSignalSpy spy(&command, &ShadcnCommand::selected);
    command.searchInput()->setText(QStringLiteral("pa"));
    QCOMPARE(command.listWidget()->item(0)->isHidden(), true);
    QCOMPARE(command.listWidget()->item(1)->isHidden(), false);
    QCOMPARE(command.firstVisibleItem()->text(), QStringLiteral("Paste"));
    QCOMPARE(command.lastVisibleItem()->text(), QStringLiteral("Paste"));

    command.activate(command.firstVisibleItem());
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.takeFirst().at(0).toString(), QStringLiteral("Paste"));

    command.searchInput()->clear();
    command.activate(command.lastVisibleItem());
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.takeFirst().at(0).toString(), QStringLiteral("delete"));

    // Return in the search box activates the first visible result.
    command.searchInput()->setText(QStringLiteral("co"));
    QTest::keyClick(command.searchInput(), Qt::Key_Return);
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.takeFirst().at(0).toString(), QStringLiteral("Copy"));
}

void WidgetTest::itemAndMarkerCarryTheirText()
{
    ShadcnItem item(nullptr, QStringLiteral("Deploy"), QStringLiteral("Running"));
    QCOMPARE(item.title(), QStringLiteral("Deploy"));
    QCOMPARE(item.description(), QStringLiteral("Running"));
    QCOMPARE(item.titleLabel()->text(), QStringLiteral("Deploy"));

    item.setTitle(QStringLiteral("Redeploy"));
    item.setDescription(QString());
    QCOMPARE(item.titleLabel()->text(), QStringLiteral("Redeploy"));
    QCOMPARE(item.descriptionLabel()->isVisibleTo(&item), false);

    ShadcnMarker marker;
    QCOMPARE(marker.text(), QStringLiteral("Status"));
    QCOMPARE(marker.variant(), QStringLiteral("default"));
    QCOMPARE(ShadcnMarker::supportedVariants().size(), 4);

    marker.setVariant(QStringLiteral("success"));
    QCOMPARE(marker.variant(), QStringLiteral("success"));
    QCOMPARE(marker.property("variant").toString(), QStringLiteral("success"));

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("unsupported variant value nope"));
    marker.setVariant(QStringLiteral("nope"));
    QCOMPARE(marker.variant(), QStringLiteral("success"));
}

void WidgetTest::bubbleSwitchesItsAlignment()
{
    ShadcnBubble bubble(QStringLiteral("Hello"));
    QCOMPARE(bubble.text(), QStringLiteral("Hello"));
    QCOMPARE(bubble.variant(), QStringLiteral("default"));
    QCOMPARE(bubble.alignment(), QStringLiteral("start"));
    QCOMPARE(bubble.rowLayout()->itemAt(0)->widget(), static_cast<QWidget*>(bubble.contentLabel()));

    bubble.setAlignment(QStringLiteral("end"));
    QCOMPARE(bubble.alignment(), QStringLiteral("end"));
    QCOMPARE(bubble.rowLayout()->itemAt(0)->spacerItem() != nullptr, true);

    bubble.setVariant(QStringLiteral("secondary"));
    QCOMPARE(bubble.property("variant").toString(), QStringLiteral("secondary"));

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("unsupported alignment value middle"));
    bubble.setAlignment(QStringLiteral("middle"));
    QCOMPARE(bubble.alignment(), QStringLiteral("end"));
}

void WidgetTest::attachmentReportsItsRemoval()
{
    ShadcnAttachment attachment(nullptr, QStringLiteral("notes.md"), QStringLiteral("12 kB"));
    QCOMPARE(attachment.name(), QStringLiteral("notes.md"));
    QCOMPARE(attachment.detail(), QStringLiteral("12 kB"));
    QCOMPARE(attachment.removeButton()->accessibleName(), QStringLiteral("Remove attachment"));

    QSignalSpy spy(&attachment, &ShadcnAttachment::removed);
    attachment.removeButton()->click();
    QCOMPARE(spy.count(), 1);

    attachment.setDetail(QString());
    QCOMPARE(attachment.detailLabel()->isVisibleTo(&attachment), false);
    attachment.setName(QStringLiteral("plan.md"));
    QCOMPARE(attachment.nameLabel()->text(), QStringLiteral("plan.md"));
}

void WidgetTest::messagesScrollIntoTheirScroller()
{
    ShadcnMessageScroller scroller;
    QCOMPARE(scroller.messages().size(), 0);

    ShadcnMessage* first = scroller.addMessage(QStringLiteral("Ada"), QStringLiteral("Hi"));
    QVERIFY(first != nullptr);
    QCOMPARE(first->author(), QStringLiteral("Ada"));
    QCOMPARE(first->content(), QStringLiteral("Hi"));
    QCOMPARE(first->bubble()->text(), QStringLiteral("Hi"));

    for (int index = 0; index < 20; ++index) {
        scroller.addMessage(QStringLiteral("Lin"), QStringLiteral("Message %1").arg(index));
    }
    QCOMPARE(scroller.messages().size(), 21);
    // The last entry in the layout stays the trailing stretch.
    QVERIFY(scroller.contentLayout()->itemAt(scroller.contentLayout()->count() - 1)->spacerItem() != nullptr);

    scroller.resize(240, 120);
    scroller.show();
    scroller.scrollToBottom();
    QTRY_COMPARE(scroller.verticalScrollBar()->value(), scroller.verticalScrollBar()->maximum());
}

void WidgetTest::sidebarCollapsesToARail()
{
    ShadcnSidebar sidebar;
    QCOMPARE(sidebar.side(), QStringLiteral("left"));
    QCOMPARE(sidebar.isCollapsed(), false);
    QCOMPARE(sidebar.minimumWidth(), 200);

    auto* label = new ShadcnLabel(QStringLiteral("Home"), &sidebar);
    sidebar.addWidget(label);

    QSignalSpy spy(&sidebar, &ShadcnSidebar::collapsedChanged);
    sidebar.setCollapsed(true);
    QCOMPARE(sidebar.isCollapsed(), true);
    QCOMPARE(sidebar.maximumWidth(), 48);
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.takeFirst().at(0).toBool(), true);

    sidebar.setCollapsed(false);
    QCOMPARE(sidebar.minimumWidth(), 200);

    sidebar.setSide(QStringLiteral("right"));
    QCOMPARE(sidebar.property("side").toString(), QStringLiteral("right"));
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("unsupported side value top"));
    sidebar.setSide(QStringLiteral("top"));
    QCOMPARE(sidebar.side(), QStringLiteral("right"));
}

void WidgetTest::dataTableExposesItsRows()
{
    ShadcnDataTable table;
    QCOMPARE(table.rowCount(), 0);

    table.setRows(QStringList({QStringLiteral("Name"), QStringLiteral("Role")}),
                  QList<QStringList>({QStringList({QStringLiteral("Sam"), QStringLiteral("Designer")}),
                                      QStringList({QStringLiteral("Ada"), QStringLiteral("Admin")})}));
    QCOMPARE(table.rowCount(), 2);
    QCOMPARE(table.columnCount(), 2);
    QCOMPARE(table.headers(), QStringList({QStringLiteral("Name"), QStringLiteral("Role")}));
    QCOMPARE(table.rowData(1), QStringList({QStringLiteral("Ada"), QStringLiteral("Admin")}));

    QSignalSpy spy(&table, &ShadcnDataTable::rowActivated);
    table.activateRow(0);
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.takeFirst().at(0).toInt(), 0);
    QCOMPARE(table.selectionModel()->isRowSelected(0, QModelIndex()), true);

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("row 9 is outside the table"));
    table.activateRow(9);
    QCOMPARE(spy.count(), 0);
}

void WidgetTest::chartParsesItsValues()
{
    ShadcnChart chart;
    QCOMPARE(chart.chartType(), QStringLiteral("line"));
    QCOMPARE(ShadcnChart::supportedChartTypes().size(), 2);
    QCOMPARE(chart.seriesCount(), 1);
    QVERIFY(chart.grab().toImage().isNull() == false);

    chart.setChartValues(QStringLiteral("12, 28, 18"));
    QCOMPARE(chart.values().size(), 3);
    QCOMPARE(chart.values().at(1), 28.0);

    chart.setChartValues(QStringLiteral(" 12 , , 20 "));
    QCOMPARE(chart.values(), QList<double>({12.0, 20.0}));

    chart.addSeries(QStringLiteral("Last week"), {8.0, 20.0, 26.0});
    QCOMPARE(chart.seriesCount(), 2);
    QCOMPARE(chart.legendText(), QStringLiteral("Series 1  Last week"));

    chart.setChartType(QStringLiteral("bar"));
    QCOMPARE(chart.property("chartType").toString(), QStringLiteral("bar"));
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("unsupported chartType value pie"));
    chart.setChartType(QStringLiteral("pie"));
    QCOMPARE(chart.chartType(), QStringLiteral("bar"));

    chart.resize(320, 200);
    QVERIFY(!chart.grab().toImage().isNull());
    chart.clearSeries();
    QCOMPARE(chart.seriesCount(), 1);
}

void WidgetTest::themeLoadsTheGeneratedStylesheet()
{
    auto* app = qobject_cast<QApplication*>(QCoreApplication::instance());
    QVERIFY(app != nullptr);
    app->setStyleSheet(QString());

    shadcn_qt::applyTheme(app, QStringLiteral("light"));
    const QString light = app->styleSheet();
    QVERIFY2(!light.isEmpty(), "the compiled resource bundle is missing base_light.qss");
    QVERIFY(light.contains(QStringLiteral("shadcn_qt_component")));

    shadcn_qt::applyTheme(app, QStringLiteral("dark"));
    const QString dark = app->styleSheet();
    QVERIFY(!dark.isEmpty());
    QVERIFY(dark != light);
}

QTEST_MAIN(WidgetTest)
#include "tst_shadcn_qt.moc"
