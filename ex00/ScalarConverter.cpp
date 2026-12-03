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

static bool is_nan(double value) { return value != value; }

static bool is_inf(double value) {
  return value == std::numeric_limits<double>::infinity() ||
         value == -std::numeric_limits<double>::infinity();
}

static bool parse_pseudo_literal(const std::string &literal, double &value) {
  if (literal == "nan" || literal == "nanf") {
    value = std::numeric_limits<double>::quiet_NaN();
  } else if (literal == "+inf" || literal == "inf" || literal == "+inff" ||
             literal == "inff") {
    value = std::numeric_limits<double>::infinity();
  } else if (literal == "-inf" || literal == "-inff") {
    value = -std::numeric_limits<double>::infinity();
  } else {
    return false;
  }
  return true;
}

static bool is_decimal_literal(const std::string &literal) {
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
  if (i < literal.length() && literal[i] == '.') {
    ++i;
    while (i < literal.length() &&
           std::isdigit(static_cast<unsigned char>(literal[i]))) {
      saw_digit = true;
      ++i;
    }
    if (i < literal.length() && literal[i] == 'f') {
      ++i;
    }
  }
  return saw_digit && i == literal.length();
}

static bool parse_literal(const std::string &literal, double &value) {
  if (parse_pseudo_literal(literal, value)) {
    return true;
  }
  if (literal.length() == 1 &&
      !std::isdigit(static_cast<unsigned char>(literal[0]))) {
    value = static_cast<unsigned char>(literal[0]);
    return true;
  }
  if (literal.length() == 3 && literal[0] == '\'' && literal[2] == '\'') {
    value = static_cast<unsigned char>(literal[1]);
    return true;
  }
  if (!is_decimal_literal(literal)) {
    return false;
  }
  value = std::strtod(literal.c_str(), NULL);
  return true;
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

std::string ScalarConverter::_to_char(const std::string &literal) {
  double value;
  if (!parse_literal(literal, value) || is_nan(value) || value < 0 ||
      value >= 128) {
    throw ScalarConverter::ImpossibleConversionException();
  }
  char const c = static_cast<char>(value);
  if (c < 32 || c > 126) {
    throw ScalarConverter::NotDisplayableException();
  }
  return "'" + std::string(1, c) + "'";
}

std::string ScalarConverter::_to_int(const std::string &literal) {
  double value;
  if (!parse_literal(literal, value) || is_nan(value) ||
      value <= static_cast<double>(INT_MIN) - 1 ||
      value >= static_cast<double>(INT_MAX) + 1) {
    throw ScalarConverter::ImpossibleConversionException();
  }
  std::ostringstream out;
  out << static_cast<int>(value);
  return out.str();
}

std::string ScalarConverter::_to_float(const std::string &literal) {
  double value;
  if (!parse_literal(literal, value)) {
    throw ScalarConverter::ImpossibleConversionException();
  }
  if (is_nan(value) || is_inf(value)) {
    return format_floating(value, "f");
  }
  if (value > std::numeric_limits<float>::max() ||
      value < -std::numeric_limits<float>::max()) {
    throw ScalarConverter::ImpossibleConversionException();
  }
  return format_floating(static_cast<float>(value), "f");
}

std::string ScalarConverter::_to_double(const std::string &literal) {
  double value;
  if (!parse_literal(literal, value)) {
    throw ScalarConverter::ImpossibleConversionException();
  }
  return format_floating(value, "");
}

void ScalarConverter::convert(const std::string &literal) {
  std::string (*const converters[])(const std::string &) = {
      &ScalarConverter::_to_char, &ScalarConverter::_to_int,
      &ScalarConverter::_to_float, &ScalarConverter::_to_double};
  const char *const labels[] = {"char: ", "int: ", "float: ", "double: "};

  for (int i = 0; i < 4; i++) {
    try {
      std::string const converted = converters[i](literal);
      std::cout << labels[i] << converted << std::endl;
    } catch (const std::exception &e) {
      std::cout << labels[i] << e.what() << std::endl;
    }
  }
}

const char *ScalarConverter::NotDisplayableException::what() const throw() {
  return "Non displayable";
}

const char *ScalarConverter::ImpossibleConversionException::what() const
    throw() {
  return "impossible";
}
