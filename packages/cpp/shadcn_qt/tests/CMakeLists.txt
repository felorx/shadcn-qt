add_executable(tst_shadcn_qt tst_shadcn_qt.cpp)

target_link_libraries(tst_shadcn_qt PRIVATE
  ShadcnQt
  Qt${QT_VERSION_MAJOR}::Test
  Qt${QT_VERSION_MAJOR}::Widgets
)

add_test(NAME shadcn_qt_widgets COMMAND tst_shadcn_qt)
set_tests_properties(shadcn_qt_widgets PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
