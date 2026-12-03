/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkatsuma <tkatsuma@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 03:44:15 by tkatsuma          #+#    #+#             */
/*   Updated: 2026/12/03 08:16:19 by tkatsuma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

#include <cstdlib>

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

static bool is_pseudo_literal(const std::string &literal) {
  return literal == "nan" || literal == "nanf" || literal == "+inf" ||
         literal == "-inf" || literal == "inf" || literal == "+inff" ||
         literal == "-inff" || literal == "inff";
}

std::string ScalarConverter::_to_char(const std::string &literal) {
  if (is_pseudo_literal(literal)) {
    throw ScalarConverter::ImpossibleConversionException();
  }

  int value;
  if (literal.length() == 1 && (literal[0] < '0' || literal[0] > '9')) {
    value = static_cast<unsigned char>(literal[0]);
  } else if (literal.length() == 3 && literal[0] == '\'' &&
             literal[2] == '\'') {
    value = static_cast<unsigned char>(literal[1]);
  } else {
    value = std::atoi(literal.c_str());
  }

  if (value < 0 || value > 127) {
    throw ScalarConverter::ImpossibleConversionException();
  }
  if (value < 32 || value > 126) {
    throw ScalarConverter::NotDisplayableException();
  }
  return "'" + std::string(1, static_cast<char>(value)) + "'";
}

std::string ScalarConverter::_to_int(const std::string &literal) {
  if (is_pseudo_literal(literal)) {
    throw ScalarConverter::ImpossibleConversionException();
  }
  int value;
  if (literal.length() == 1 && (literal[0] < '0' || literal[0] > '9')) {
    value = static_cast<unsigned char>(literal[0]);
  } else if (literal.length() == 3 && literal[0] == '\'' &&
             literal[2] == '\'') {
    return literal;
  }
  std::string ScalarConverter::_to_float(const std::string &literal) {
    return literal;
  }
  std::string ScalarConverter::_to_double(const std::string &literal) {
    return literal;
  }

#include <iostream>
#include <string>
  void ScalarConverter::convert(const std::string &literal) {
    try {
      std::string const converted = _to_char(literal);
      std::cout << "char: " << converted << std::endl;
    } catch (const std::exception &e) {
      std::cout << "char: " << e.what() << std::endl;
    }
    // std::cout << "int: " << _to_int(literal) << std::endl;
    // std::cout << "float: " << _to_float(literal) << std::endl;
    // std::cout << "double: " << _to_double(literal) << std::endl;
  }
