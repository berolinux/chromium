// Copyright 2025 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef UI_QT_PRINTING_PRINT_DIALOG_QT_H_
#define UI_QT_PRINTING_PRINT_DIALOG_QT_H_

#include <memory>
#include <string>

#include "base/files/file_path.h"
#include "base/memory/raw_ptr.h"
#include "base/memory/weak_ptr.h"
#include "base/sequence_checker.h"
#include "base/task/sequenced_task_runner.h"
#include "printing/buildflags/buildflags.h"
#include "printing/print_dialog_linux_interface.h"
#include "printing/printing_context_linux.h"
#include "ui/qt/qt_interface.h"

namespace printing {
class MetafilePlayer;
class PrintSettings;
}  // namespace printing

using printing::PrintingContextLinux;

// Qt implementation of the Linux print dialog interface.
class PrintDialogQt : public printing::PrintDialogLinuxInterface {
 public:
  PrintDialogQt(PrintingContextLinux* context, qt::QtInterface* shim);

  PrintDialogQt(const PrintDialogQt&) = delete;
  PrintDialogQt& operator=(const PrintDialogQt&) = delete;
  ~PrintDialogQt() override;

  // printing::PrintDialogLinuxInterface implementation.
  void UseDefaultSettings() override;
  void UpdateSettings(
      std::unique_ptr<printing::PrintSettings> settings) override;
#if BUILDFLAG(ENABLE_OOP_PRINTING_NO_OOP_BASIC_PRINT_DIALOG)
  void LoadPrintSettings(const printing::PrintSettings& settings) override;
#endif
  void ShowDialog(
      gfx::NativeView parent_view,
      bool has_selection,
      PrintingContextLinux::PrintSettingsCallback callback) override;
  void PrintDocument(const printing::MetafilePlayer& metafile,
                     const std::u16string& document_name) override;

 private:
  // Initializes |context_|'s PrintSettings from Qt printing settings.
  void InitPrintSettings(std::unique_ptr<printing::PrintSettings> settings,
                         const qt::PrintingSettings& qt_settings);

  // Sends the document to the printer via CUPS.
  void SendDocumentToPrinter(const std::u16string& document_name);

  raw_ptr<PrintingContextLinux> context_;
  raw_ptr<qt::QtInterface> shim_;

  // Stored printer settings from the last dialog/settings update, used for
  // submitting the print job via CUPS.
  std::string printer_name_;
  int copies_ = 1;
  bool collate_ = false;
  bool landscape_ = false;

  base::FilePath path_to_pdf_;

  const scoped_refptr<base::SequencedTaskRunner> task_runner_;

  SEQUENCE_CHECKER(sequence_checker_);

  base::WeakPtrFactory<PrintDialogQt> weak_factory_{this};
};

#endif  // UI_QT_PRINTING_PRINT_DIALOG_QT_H_