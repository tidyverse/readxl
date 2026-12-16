# we get correct dates prior to March 1, 1900, in 1900 date system [xlsx]

    Code
      df <- read_excel(test_sheet("dates-leap-year-1900-xlsx.xlsx"), col_types = c(
        "date", "text", "logical"))
    Condition
      Warning:
      NA inserted for impossible 1900-02-29 datetime in A5 / R5C1

# we get correct dates prior to March 1, 1900, in 1900 date system [xls]

    Code
      df <- read_excel(test_sheet("dates-leap-year-1900-xls.xls"), col_types = c(
        "date", "text", "logical"))
    Condition
      Warning:
      NA inserted for impossible 1900-02-29 datetime in A5 / R5C1

# pre-1900 date warnings use absolute worksheet locations

    Code
      df <- read_excel(test_sheet("dates-before-1900.xlsx"), range = "B3:C5",
      col_names = "date", col_types = c("skip", "date"))
    Condition
      Warning:
      NA inserted for an unsupported date prior to 1900 in C4 / R4C3

