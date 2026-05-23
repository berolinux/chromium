// Copyright 2025 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef UI_QT_PRINTING_PRINTING_QT_UTIL_H_
#define UI_QT_PRINTING_PRINTING_QT_UTIL_H_

#include "ui/gfx/geometry/size.h"
#include "ui/qt/qt_interface.h"

namespace printing {
class PrintSettings;
}  // namespace printing

// Initializes a PrintSettings object from Qt printing settings.
void InitPrintSettingsQt(const qt::PrintingSettings& qt_settings,
                         printing::PrintSettings* print_settings);

// Obtains the paper size through Qt.
gfx::Size GetPdfPaperSizeDeviceUnitsQt(qt::QtInterface* shim,
                                        int device_units_per_inch);

#endif  // UI_QT_PRINTING_PRINTING_QT_UTIL_H_