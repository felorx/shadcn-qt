cmake_minimum_required(VERSION 3.16)
project(ShadcnQt VERSION 0.2.6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Core)

add_library(ShadcnQt STATIC
  src/Theme.cpp
  src/ShadcnPushButton.cpp
  src/ShadcnCard.cpp
  src/ShadcnInput.cpp
  src/ShadcnLabel.cpp
  src/ShadcnBadge.cpp
  src/ShadcnSeparator.cpp
  src/ShadcnProgress.cpp
  src/ShadcnSkeleton.cpp
  src/ShadcnAlert.cpp
  src/ShadcnTextArea.cpp
  src/ShadcnSelect.cpp
  src/ShadcnSlider.cpp
  src/ShadcnCheckbox.cpp
  src/ShadcnRadioButton.cpp
  src/ShadcnTabs.cpp
  src/ShadcnToggle.cpp
  src/ShadcnButtonGroup.cpp
  src/ShadcnToggleGroup.cpp
  src/ShadcnInputGroup.cpp
  src/ShadcnKbd.cpp
  src/ShadcnEmpty.cpp
  src/ShadcnBreadcrumb.cpp
  src/ShadcnPagination.cpp
  src/ShadcnTable.cpp
  src/ShadcnScrollArea.cpp
  src/ShadcnResizable.cpp
  src/ShadcnNativeSelect.cpp
  src/ShadcnDatePicker.cpp
  src/ShadcnSwitch.cpp
  src/ShadcnAvatar.cpp
  src/ShadcnSpinner.cpp
  src/ShadcnAspectRatio.cpp
  src/ShadcnDirection.cpp
  src/ShadcnCollapsible.cpp
  src/ShadcnDropdownMenu.cpp
  src/ShadcnContextMenu.cpp
  src/ShadcnMenubar.cpp
  src/ShadcnToast.cpp
  src/ShadcnSonner.cpp
  src/ShadcnHoverCard.cpp
  src/ShadcnNavigationMenu.cpp
  src/ShadcnCommand.cpp
  src/ShadcnItem.cpp
  src/ShadcnMarker.cpp
  src/ShadcnBubble.cpp
  src/ShadcnAttachment.cpp
  src/ShadcnMessage.cpp
  src/ShadcnMessageScroller.cpp
  src/ShadcnSidebar.cpp
  src/ShadcnDataTable.cpp
  src/ShadcnChart.cpp
  src/ShadcnAccordion.cpp
  src/ShadcnRadioGroup.cpp
  src/ShadcnField.cpp
  src/ShadcnCalendar.cpp
  src/ShadcnDialog.cpp
  src/ShadcnAlertDialog.cpp
  src/ShadcnSheet.cpp
  src/ShadcnDrawer.cpp
  src/ShadcnPopover.cpp
  src/ShadcnTooltip.cpp
  src/ShadcnCombobox.cpp
  src/ShadcnInputOTP.cpp
  src/ShadcnCarousel.cpp
  src/ShadcnTypography.cpp
  src/ShadcnTabPane.cpp
  include/shadcn_qt/ShadcnPushButton.h
  include/shadcn_qt/ShadcnCard.h
  include/shadcn_qt/ShadcnInput.h
  include/shadcn_qt/ShadcnLabel.h
  include/shadcn_qt/ShadcnBadge.h
  include/shadcn_qt/ShadcnSeparator.h
  include/shadcn_qt/ShadcnProgress.h
  include/shadcn_qt/ShadcnSkeleton.h
  include/shadcn_qt/ShadcnAlert.h
  include/shadcn_qt/ShadcnTextArea.h
  include/shadcn_qt/ShadcnSelect.h
  include/shadcn_qt/ShadcnSlider.h
  include/shadcn_qt/ShadcnCheckbox.h
  include/shadcn_qt/ShadcnRadioButton.h
  include/shadcn_qt/ShadcnTabs.h
  include/shadcn_qt/ShadcnToggle.h
  include/shadcn_qt/ShadcnButtonGroup.h
  include/shadcn_qt/ShadcnToggleGroup.h
  include/shadcn_qt/ShadcnInputGroup.h
  include/shadcn_qt/ShadcnKbd.h
  include/shadcn_qt/ShadcnEmpty.h
  include/shadcn_qt/ShadcnBreadcrumb.h
  include/shadcn_qt/ShadcnPagination.h
  include/shadcn_qt/ShadcnTable.h
  include/shadcn_qt/ShadcnScrollArea.h
  include/shadcn_qt/ShadcnResizable.h
  include/shadcn_qt/ShadcnNativeSelect.h
  include/shadcn_qt/ShadcnDatePicker.h
  include/shadcn_qt/ShadcnSwitch.h
  include/shadcn_qt/ShadcnAvatar.h
  include/shadcn_qt/ShadcnSpinner.h
  include/shadcn_qt/ShadcnAspectRatio.h
  include/shadcn_qt/ShadcnDirection.h
  include/shadcn_qt/ShadcnCollapsible.h
  include/shadcn_qt/ShadcnDropdownMenu.h
  include/shadcn_qt/ShadcnContextMenu.h
  include/shadcn_qt/ShadcnMenubar.h
  include/shadcn_qt/ShadcnToast.h
  include/shadcn_qt/ShadcnSonner.h
  include/shadcn_qt/ShadcnHoverCard.h
  include/shadcn_qt/ShadcnNavigationMenu.h
  include/shadcn_qt/ShadcnCommand.h
  include/shadcn_qt/ShadcnItem.h
  include/shadcn_qt/ShadcnMarker.h
  include/shadcn_qt/ShadcnBubble.h
  include/shadcn_qt/ShadcnAttachment.h
  include/shadcn_qt/ShadcnMessage.h
  include/shadcn_qt/ShadcnMessageScroller.h
  include/shadcn_qt/ShadcnSidebar.h
  include/shadcn_qt/ShadcnDataTable.h
  include/shadcn_qt/ShadcnChart.h
  include/shadcn_qt/ShadcnAccordion.h
  include/shadcn_qt/ShadcnRadioGroup.h
  include/shadcn_qt/ShadcnField.h
  include/shadcn_qt/ShadcnCalendar.h
  include/shadcn_qt/ShadcnDialog.h
  include/shadcn_qt/ShadcnAlertDialog.h
  include/shadcn_qt/ShadcnSheet.h
  include/shadcn_qt/ShadcnDrawer.h
  include/shadcn_qt/ShadcnPopover.h
  include/shadcn_qt/ShadcnTooltip.h
  include/shadcn_qt/ShadcnCombobox.h
  include/shadcn_qt/ShadcnInputOTP.h
  include/shadcn_qt/ShadcnCarousel.h
  include/shadcn_qt/ShadcnTypography.h
  include/shadcn_qt/ShadcnTabPane.h
  shadcn_qt.qrc
)
add_library(shadcn_qt::ShadcnQt ALIAS ShadcnQt)

target_include_directories(ShadcnQt PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_link_libraries(ShadcnQt PUBLIC Qt${QT_VERSION_MAJOR}::Widgets)

option(SHADCN_QT_BUILD_TESTS "Build the QtTest suite for the C++ widgets" OFF)
if(SHADCN_QT_BUILD_TESTS)
  enable_testing()
  find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Test)
  add_subdirectory(tests)
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
set(SHADCN_QT_CMAKE_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/ShadcnQt)
set(SHADCN_QT_REPOSITORY_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../../..)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/ShadcnQtConfigVersion.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)

install(TARGETS ShadcnQt
  EXPORT ShadcnQtTargets
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY include/shadcn_qt
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  FILES_MATCHING PATTERN "*.h"
)

install(EXPORT ShadcnQtTargets
  FILE ShadcnQtTargets.cmake
  NAMESPACE shadcn_qt::
  DESTINATION ${SHADCN_QT_CMAKE_DIR}
)

install(FILES ShadcnQtConfig.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/ShadcnQtConfigVersion.cmake
  DESTINATION ${SHADCN_QT_CMAKE_DIR}
)

install(FILES
  ${SHADCN_QT_REPOSITORY_ROOT}/LICENSE
  ${SHADCN_QT_REPOSITORY_ROOT}/NOTICE.md
  ${SHADCN_QT_REPOSITORY_ROOT}/LICENSES/GPL-3.0-only.txt
  ${SHADCN_QT_REPOSITORY_ROOT}/LICENSES/LicenseRef-Shadcn-Qt-Commercial.txt
  DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/ShadcnQt
)
