/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkatsuma <tkatsuma@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 03:44:15 by tkatsuma          #+#    #+#             */
/*   Updated: 2026/11/26 04:37:30 by tkatsuma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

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

std::string ScalarConverter::_to_char(const std::string &literal) {
  return literal;
}
std::string ScalarConverter::_to_int(const std::string &literal) {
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
  std::cout << "char: " << literal << std::endl;
  std::cout << "char: " << literal << std::endl;
  std::cout << "char: " << literal << std::endl;
  std::cout << "char: " << literal << std::endl;
}
