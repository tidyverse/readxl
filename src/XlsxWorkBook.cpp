#include "XlsxWorkBook.h"

[[cpp11::register]]
cpp11::strings xlsx_sheets(std::string path) {
  return XlsxWorkBook(path).sheets();
}

[[cpp11::register]]
cpp11::list xlsx_sheet_info(std::string path) {
  using namespace cpp11::literals;
  XlsxWorkBook wb(path);
  return cpp11::writable::list({"name"_nm = wb.sheets(),
                               "state"_nm = wb.sheetStates()});
}

[[cpp11::register]]
std::vector<std::string> xlsx_strings(std::string path) {
  return XlsxWorkBook(path).stringTable();
}

[[cpp11::register]]
std::set<int> xlsx_date_formats(std::string path) {
  return XlsxWorkBook(path).dateFormats();
}
