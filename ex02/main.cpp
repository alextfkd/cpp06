/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkatsuma <tkatsuma@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 07:59:39 by tkatsuma          #+#    #+#             */
/*   Updated: 2026/12/04 08:41:30 by tkatsuma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cstdlib>
#include <ctime>
#include <iostream>

#include "Functions.hpp"

int main() {
  std::srand(static_cast<unsigned int>(std::time(NULL)));
  for (int i = 0; i < 5; i++) {
    Base* base = generate();
    std::cout << "pointer:   ";
    identify(base);
    std::cout << "reference: ";
    identify(*base);
    delete base;
  }
  return 0;
}
