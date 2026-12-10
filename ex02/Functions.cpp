/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Functions.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkatsuma <tkatsuma@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 08:45:48 by tkatsuma          #+#    #+#             */
/*   Updated: 2026/12/04 08:54:22 by tkatsuma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Functions.hpp"

#include <cstdlib>
#include <iostream>

#include "A.hpp"
#include "B.hpp"
#include "C.hpp"

// Including the typeinfo header is forbidden.

/*
It randomly instantiates A, B, or C and returns the instance as a Base pointer.
Feel free to use anything you like for the random choice implementation.
*/
Base* generate(void) {
  switch (std::rand() % 3) {
    case 0:
      return new A();
    case 1:
      return new B();
    default:
      return new C();
  }
}

/*
It prints the actual type of the object pointed to by p: "A", "B", or "C".
*/
void identify(Base* p) {
  if (dynamic_cast<A*>(p)) {
    std::cout << "A" << std::endl;
  } else if (dynamic_cast<B*>(p)) {
    std::cout << "B" << std::endl;
  } else if (dynamic_cast<C*>(p)) {
    std::cout << "C" << std::endl;
  }
}

/*
It prints the actual type of the object referenced by p: "A", "B", or "C".
Using a pointer inside this function is forbidden.
*/
void identify(Base& p) {
  try {
    (void)dynamic_cast<A&>(p);
    std::cout << "A" << std::endl;
    return;
  } catch (...) {
  }
  try {
    (void)dynamic_cast<B&>(p);
    std::cout << "B" << std::endl;
    return;
  } catch (...) {
  }
  try {
    (void)dynamic_cast<C&>(p);
    std::cout << "C" << std::endl;
  } catch (...) {
  }
}
