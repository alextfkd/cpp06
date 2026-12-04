/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkatsuma <tkatsuma@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 03:44:15 by tkatsuma          #+#    #+#             */
/*   Updated: 2026/12/03 08:58:21 by tkatsuma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

#include <cctype>
#include <cerrno>
#include <climits>
#include <cstdlib>
#include <limits>
#include <sstream>

/*
Write a class ScalarConverter that will contain only one static method "convert"
that will take as a parameter a string representation of a C++ literal in its
most common form and output its value in the following series of scalar types:
• char
• int
• float
• double

As this class doesn’t need to store anything at all, it must not be instantiable
by users. Except for char parameters, only the decimal notation will be used.

Examples of char literals: ’c’, ’a’, ...
To make things simple, please note that non-displayable characters shouldn’t be
used as inputs. If a conversion to char is not displayable, print an informative
message.

Examples of int literals: 0, -42, 42...
Examples of float literals: 0.0f, -4.2f, 4.2f...
You have to handle these pseudo-literals as well (you know, for science): -inff,
+inff, and nanf.

Examples of double literals: 0.0, -4.2, 4.2...
You have to handle these pseudo-literals as well (you know, for fun): -inf,
+inf, and nan.
*/

enum LiteralType { kChar, kInt, kFloat, kDouble, kInvalid };

static bool is_nan(double value) { return value != value; }

static bool is_inf(double value) {
  return value == std::numeric_limits<double>::infinity() ||
         value == -std::numeric_limits<double>::infinity();
}

static bool is_float_pseudo_literal(const std::string &literal) {
  return literal == "nanf" || literal == "+inff" || literal == "-inff" ||
         literal == "inff";
}

static bool is_double_pseudo_literal(const std::string &literal) {
  return literal == "nan" || literal == "+inf" || literal == "-inf" ||
         literal == "inf";
}

static bool is_char_literal(const std::string &literal) {
  if (literal.length() == 1) {
    return !std::isdigit(static_cast<unsigned char>(literal[0]));
  }
  return literal.length() == 3 && literal[0] == '\'' && literal[2] == '\'';
}

static LiteralType detect_decimal_type(const std::string &literal) {
  std::string::size_type i = 0;
  if (i < literal.length() && (literal[i] == '+' || literal[i] == '-')) {
    ++i;
  }
  bool saw_digit = false;
  while (i < literal.length() &&
         std::isdigit(static_cast<unsigned char>(literal[i]))) {
    saw_digit = true;
    ++i;
  }
  if (i == literal.length()) {
    return saw_digit ? kInt : kInvalid;
  }
  if (literal[i] != '.') {
    return kInvalid;
  }
  ++i;
  while (i < literal.length() &&
         std::isdigit(static_cast<unsigned char>(literal[i]))) {
    saw_digit = true;
    ++i;
  }
  if (!saw_digit) {
    return kInvalid;
  }
  if (i == literal.length()) {
    return kDouble;
  }
  if (literal[i] == 'f' && i + 1 == literal.length()) {
    return kFloat;
  }
  return kInvalid;
}

static LiteralType detect_type(const std::string &literal) {
  if (is_float_pseudo_literal(literal)) {
    return kFloat;
  }
  if (is_double_pseudo_literal(literal)) {
    return kDouble;
  }
  if (is_char_literal(literal)) {
    return kChar;
  }
  return detect_decimal_type(literal);
}

static double parse_floating(const std::string &literal) {
  if (literal == "nan" || literal == "nanf") {
    return std::numeric_limits<double>::quiet_NaN();
  }
  if (literal == "+inf" || literal == "inf" || literal == "+inff" ||
      literal == "inff") {
    return std::numeric_limits<double>::infinity();
  }
  if (literal == "-inf" || literal == "-inff") {
    return -std::numeric_limits<double>::infinity();
  }
  return std::strtod(literal.c_str(), NULL);
}

static bool fits_char(double value) {
  return !is_nan(value) && value >= 0 && value < 128;
}

static bool fits_int(double value) {
  return !is_nan(value) && value > static_cast<double>(INT_MIN) - 1 &&
         value < static_cast<double>(INT_MAX) + 1;
}

static bool fits_float(double value) {
  return is_nan(value) || is_inf(value) ||
         (value <= std::numeric_limits<float>::max() &&
          value >= -std::numeric_limits<float>::max());
}

static std::string format_floating(double value, const std::string &suffix) {
  if (is_nan(value)) {
    return "nan" + suffix;
  }
  if (is_inf(value)) {
    return (value > 0 ? "+inf" : "-inf") + suffix;
  }
  std::ostringstream out;
  out << value;
  std::string result = out.str();
  if (result.find_first_of(".e") == std::string::npos) {
    result += ".0";
  }
  return result + suffix;
}

static void print_impossible(const std::string &label) {
  std::cout << label << ": impossible" << std::endl;
}

static void print_char(char c) {
  if (c < 32 || c > 126) {
    std::cout << "char: Non displayable" << std::endl;
  } else {
    std::cout << "char: '" << c << "'" << std::endl;
  }
}

static void print_int(int i) { std::cout << "int: " << i << std::endl; }

static void print_float(float f) {
  std::cout << "float: " << format_floating(f, "f") << std::endl;
}

static void print_double(double d) {
  std::cout << "double: " << format_floating(d, "") << std::endl;
}

static void print_all_impossible() {
  print_impossible("char");
  print_impossible("int");
  print_impossible("float");
  print_impossible("double");
}

void ScalarConverter::_from_char(char c) {
  print_char(c);
  print_int(static_cast<int>(c));
  print_float(static_cast<float>(c));
  print_double(static_cast<double>(c));
}

void ScalarConverter::_from_int(int i) {
  if (fits_char(i)) {
    print_char(static_cast<char>(i));
  } else {
    print_impossible("char");
  }
  print_int(i);
  print_float(static_cast<float>(i));
  print_double(static_cast<double>(i));
}

void ScalarConverter::_from_float(float f) {
  if (fits_char(f)) {
    print_char(static_cast<char>(f));
  } else {
    print_impossible("char");
  }
  if (fits_int(f)) {
    print_int(static_cast<int>(f));
  } else {
    print_impossible("int");
  }
  print_float(f);
  print_double(static_cast<double>(f));
}

void ScalarConverter::_from_double(double d) {
  if (fits_char(d)) {
    print_char(static_cast<char>(d));
  } else {
    print_impossible("char");
  }
  if (fits_int(d)) {
    print_int(static_cast<int>(d));
  } else {
    print_impossible("int");
  }
  if (fits_float(d)) {
    print_float(static_cast<float>(d));
  } else {
    print_impossible("float");
  }
  print_double(d);
}

void ScalarConverter::convert(const std::string &literal) {
  switch (detect_type(literal)) {
    case kChar:
      _from_char(literal.length() == 1 ? literal[0] : literal[1]);
      break;
    case kInt: {
      errno            = 0;
      long const value = std::strtol(literal.c_str(), NULL, 10);
      if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        print_all_impossible();
      } else {
        _from_int(static_cast<int>(value));
      }
      break;
    }
    case kFloat: {
      double const value = parse_floating(literal);
      if (!fits_float(value)) {
        print_all_impossible();
      } else {
        _from_float(static_cast<float>(value));
      }
      break;
    }
    case kDouble: {
      errno              = 0;
      double const value = parse_floating(literal);
      if (errno == ERANGE) {
        print_all_impossible();
      } else {
        _from_double(value);
      }
      break;
    }
    case kInvalid:
      print_all_impossible();
      break;
  }
}
