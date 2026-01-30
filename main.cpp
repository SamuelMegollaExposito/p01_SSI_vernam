
// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Seguridad en Sistemas Informáticos
// Curso: 3º
// Práctica 1: Cifrado Vernam
// Autor: Samuel Megolla Expósito
// Correo: alu0101567198@ull.edu.es
// Fecha: 30/01/2026
// Archivo: main.cpp
// Descripción: Implementación del cifrado Vernam.
// Este programa permite cifrar y descifrar mensajes 
// utilizando una clave aleatoria del mismo tamaño que el mensaje.
// Requisitos: Compilador C++14 o superior.
// Historial de revisiones
// 30/1/2026 - Creación (primera versión) del código
#include <iostream>
#include <string>
#include <bitset>
#include <cstdlib>
#include <ctime>

// Convierte un texto ASCII a binario
std::string textoABinario(const std::string& texto) {
    std::string binario = "";
    for (char c : texto) {
        std::bitset<8> bits(c); // 8 bits por caracter
        binario += bits.to_string(); // Convierte los bits a cadena
    }
    return binario;
}

// Convierte binario a texto ASCII
std::string binarioATexto(const std::string& binario) {
    std::string texto = "";
    for (size_t i = 0; i < binario.size(); i += 8) {
        std::bitset<8> bits(binario.substr(i, 8)); // Toma 8 bits
        texto += static_cast<char>(bits.to_ulong()); // Convierte de bits a unsingned long y luego a char
    }
    return texto;
}

// Aplica XOR bit a bit
std::string xorBinario(const std::string& bin1, const std::string& bin2) {
    std::string resultado = "";
    for (size_t i = 0; i < bin1.size(); i++) {
        resultado += (bin1[i] == bin2[i]) ? '0' : '1'; // si son iguales 0, si no 1
    }
    return resultado;
}

// Genera una clave binaria aleatoria
std::string generarClaveAleatoria(size_t longitud) {
    std::string clave = "";
    for (size_t i = 0; i < longitud; i++) {
        clave += (std::rand() % 2) ? '1' : '0'; // Genera 0 o 1 aleatoriamente
    }
    return clave;
}

int main() {
    std::srand(std::time(nullptr)); // Semilla aleatoria

    std::string mensaje;

    std::cout << "Introduce el mensaje: ";
    std::getline(std::cin, mensaje);

    // Mensaje original en binario
    std::string mensajeBinario = textoABinario(mensaje);
    std::cout << "\nMensaje original en binario: " << mensajeBinario << std::endl;
    std::cout << "Longitud del mensaje binario: " << mensajeBinario.length() << std::endl;

    // Clave aleatoria
    std::string clave = generarClaveAleatoria(mensajeBinario.length());
    std::cout << "\nClave aleatoria: " << clave << std::endl;

    // Cifrado
    std::string cifradoBinario = xorBinario(mensajeBinario, clave);
    std::cout << "\nMensaje cifrado en binario: " << cifradoBinario << std::endl;

    std::string mensajeCifrado = binarioATexto(cifradoBinario);
    std::cout << "Mensaje cifrado: " << mensajeCifrado << std::endl;

    // Descifrado
    std::string descifradoBinario = xorBinario(cifradoBinario, clave);
    std::string mensajeOriginal = binarioATexto(descifradoBinario);

    std::cout << "\n--- Descifrado ---" << std::endl;
    std::cout << "Mensaje original en binario: " << descifradoBinario << std::endl;
    std::cout << "Mensaje original: " << mensajeOriginal << std::endl;

    return 0;
}
