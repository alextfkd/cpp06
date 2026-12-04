/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkatsuma <tkatsuma@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 05:52:00 by tkatsuma          #+#    #+#             */
/*   Updated: 2026/12/04 07:35:30 by tkatsuma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>

#include "Data.hpp"
#include "Serializer.hpp"

/*
Write a program to test that your class works as expected.
You must create a non-empty (meaning it has data members) Data structure.
Use serialize() on the address of the Data object and pass its return value to
deserialize(). Then, ensure the return value of deserialize() compares equal to
the original pointer.
*/
int main() {
  Data data;
  data.id   = 42;
  data.name = "Marvin";

  uintptr_t const raw      = Serializer::serialize(&data);
  Data *const     restored = Serializer::deserialize(raw);

  std::cout << "original pointer: " << &data << std::endl;
  std::cout << "serialized value: " << raw << std::endl;
  std::cout << "restored pointer: " << restored << std::endl;

  if (restored == &data) {
    std::cout << "OK: restored pointer equals the original" << std::endl;
  } else {
    std::cout << "KO: restored pointer differs from the original" << std::endl;
    return 1;
  }

  std::cout << "restored data: id=" << restored->id
            << ", name=" << restored->name << std::endl;
  return 0;
}
