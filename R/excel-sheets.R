#' List all sheets in an excel spreadsheet
#'
#' The list of sheet names is especially useful when you want to iterate over
#' all of the sheets in a workbook. The [readxl Workflows article](https://readxl.tidyverse.org/articles/readxl-workflows.html)
#' provides several worked examples of this, showing how to combine readxl with
#' other packages in the tidyverse, such as purrr, or with base R functions like
#' [lapply()].
#'
#' Use `excel_sheet_info()` to identify hidden sheets. Both functions list
#' sheets in workbook order, including hidden sheets.
#'
#' @inheritParams read_excel
#' @returns `excel_sheets()` returns a character vector of sheet names.
#'   `excel_sheet_info()` returns a tibble with character columns `name` and
#'   `state`. Sheet states are `"visible"`, `"hidden"`, and `"veryHidden"`.
#'   Very hidden sheets cannot be unhidden from the Excel sheet menu.
#' @export
#' @examples
#' excel_sheets(readxl_example("datasets.xlsx"))
#' excel_sheets(readxl_example("datasets.xls"))
#' excel_sheet_info(readxl_example("datasets.xlsx"))
#'
#' # To load all sheets in a workbook, use lapply()
#' path <- readxl_example("datasets.xls")
#' lapply(excel_sheets(path), read_excel, path = path)
excel_sheets <- function(path, password = NULL) {
  workbook_sheets(path, password, xls_sheets, xlsx_sheets)
}

#' @rdname excel_sheets
#' @export
excel_sheet_info <- function(path, password = NULL) {
  info <- workbook_sheets(path, password, xls_sheet_info, xlsx_sheet_info)
  tibble::as_tibble(info)
}

workbook_sheets <- function(path, password, xls, xlsx) {
  path <- check_file(path)
  if (is_encrypted_xlsx(path)) {
    path <- decrypt_xlsx(path, password)
    on.exit(unlink(path), add = TRUE)
    return(xlsx(path))
  }
  format <- check_format(path)
  switch(format, xls = xls(path), xlsx = xlsx(path))
}
