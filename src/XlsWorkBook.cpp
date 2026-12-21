#include "XlsWorkBook.h"

[[cpp11::register]]
cpp11::strings xls_sheets(std::string path) {
  XlsWorkBook wb(path);
  return wb.sheets();
}

[[cpp11::register]]
cpp11::list xls_sheet_info(std::string path) {
  using namespace cpp11::literals;
  XlsWorkBook wb(path);
  return cpp11::writable::list({"name"_nm = wb.sheets(),
                               "state"_nm = wb.sheetStates()});
}

[[cpp11::register]]
std::set<int> xls_date_formats(std::string path) {
  return XlsWorkBook(path).dateFormats();
}
