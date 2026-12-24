# Práctica 1: cifrado de Vernam

Implementación en C++ del **cifrado de Vernam** con una clave aleatoria de la misma longitud que el mensaje. Práctica de la asignatura **Seguridad en Sistemas Informáticos (SSI)** de la Universidad de La Laguna.

## Cómo funciona

1. El mensaje se convierte a binario, con 8 bits por byte.
2. Se genera una clave binaria aleatoria de la misma longitud.
3. Se aplica XOR bit a bit entre el mensaje y la clave.

Para descifrar se repite el XOR con la misma clave, ya que `(M XOR K) XOR K = M`.

El cifrado solo es seguro si la clave es realmente aleatoria, tan larga como el mensaje, secreta y de un solo uso. Por eso se genera con `std::random_device`, sin una semilla basada en la hora.

## Compilación y ejecución

```bash
g++ -std=c++17 -Wall -Wextra -o vernam main.cpp
./vernam
```

En Windows, usa una versión reciente de MinGW (GCC 9.2 o posterior): en las anteriores, `std::random_device` devuelve siempre la misma secuencia.

## Ejemplo

La clave cambia en cada ejecución, así que el mensaje cifrado también:

```text
Introduce el mensaje: SOL

Mensaje original en binario: 010100110100111101001100
Longitud del mensaje binario: 24

Clave aleatoria: 001111000001100101110011

Mensaje cifrado en binario: 011011110101011000111111
Mensaje cifrado: oV?

--- Descifrado ---
Mensaje original en binario: 010100110100111101001100
Mensaje original: SOL
```

El mensaje cifrado puede contener caracteres no imprimibles; la versión en binario siempre se lee bien.

## Autor

Samuel Megolla Expósito
