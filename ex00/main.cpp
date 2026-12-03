/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkatsuma <tkatsuma@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 03:56:14 by tkatsuma          #+#    #+#             */
/*   Updated: 2026/11/26 04:31:14 by tkatsuma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>

#include "ScalarConverter.hpp"

int main(int argc, char **argv) {
  // Argument validation
  if (argc != 2) {
    std::cout << "Usage: " << argv[0] << " <literal>" << std::endl;
    return 1;
  }
  ScalarConverter::convert(std::string(argv[1]));
  return 0;
}
