#include <iostream>
#include <cstdint>
#include <iomanip>
#include <string>
#include <cstring>
#include "decrypt.h"
#include "cypher.h"

//
// 😃 - veretiys, veiksmei, lai kods strada 🙏🙏🙏
// 

void inputToMatrix(uint8_t matrica[4][4]) {
    std::string input;
    
    std::cout << "Ievadat maksimums 16 baitu garu tekstu" << std::endl;
    std::getline(std::cin, input);

    if (input.length() > 16) {
        std::cout << "Kļūda: max 16 baiti.\n, Ievadiet īsāku tekstu." << std::endl;
    }

    for (int i = 0; i < 16; i++) {
        if (i < (int)input.length())
            matrica[i % 4][i / 4] = input[i]; // %atlikums 0 1 2 3/ 0 1 2 3  | / 0000 1111 2222 3333
        else
            matrica[i % 4][i / 4] = 0x00;  // padding
    }
}

void printState(uint8_t matrica[4][4]) {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++)
            std::cout << std::hex << std::setw(2) << std::setfill('0')
            << (int)matrica[r][c] << ' ';
        std::cout << '\n';
    }
}

std::string matrixToString( uint8_t matrica[4][4]) {
    std::string text;
    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r < 4; ++r) {
            uint8_t byteVal = (int)matrica[r][c];
            text.push_back(byteVal);
        }
    }
    std::cout << "Matrica kā teksts: " << text << std::endl;
    return text;
}

std::string matrixToHEXString( uint8_t matrica[4][4]) {

    std::ostringstream text;
    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r < 4; ++r) {
            //std::hex; std::setw(2); std::setfill('0');
            uint8_t byte = matrica[r][c];
            text << std::hex << std::setw(2) << std::setfill('0') << (int)byte;
        }
    }
    std::string hexMatrica = text.str();
    std::cout << "Matrica kā heksadecimālais teksts: " << hexMatrica << std::endl;
    return hexMatrica;
}

void hexToMatrix(uint8_t matrica[4][4], std::string hextext){
    //pectam dataisit https://cplusplus.com/reference/string/stoi/
    std::string temp; int rinda = 0; int kolonna = 0;

    for(int i = 0;i < 32; i += 2){
    temp = temp + hextext[i] + hextext[i+1];

        if(temp.length() == 2){
            matrica[rinda][kolonna] = uint8_t(std::stoi(temp,nullptr,16));
            rinda++;
            if(rinda == 4){rinda = 0; kolonna++;}
            temp.clear();
        }
    }
}

int main()
{
    uint8_t w[44][4] = {}; // inicalizet visus baitus
    int izvele = 0;
    std::cout << "#################################################" << std::endl;
    std::cout << "##################### AES - 128 #################" << std::endl;
    std::cout << "#################################################" << std::endl;
    std::cout << "#1  - šifrēšana# 2 - atšifrēšana# 3 - debug(abi)#" << std::endl;
    std::cout << "#################################################" << std::endl;
    std::cout << "Izvele: "; std::cin >> izvele;

    uint8_t masterKey[4][4] = { // Key = 2b 7e 15 16 28 ae d2 a6 ab f7 15 88 09 cf 4f 3c
    { 0x2b, 0x28, 0xab, 0x09 },
    { 0x7e, 0xae, 0xf7, 0xcf },
    { 0x15, 0xd2, 0x15, 0x4f },
    { 0x16, 0xa6, 0x88, 0x3c }
    };  

    uint8_t matrica[4][4] = {
        { 0x32, 0x88, 0x31, 0xe0 },
        { 0x43, 0x5a, 0x31, 0x37 },
        { 0xf6, 0x30, 0x98, 0x07 },
        { 0xa8, 0x8d, 0xa2, 0x34 }
    };
   // printState(matrica); 
   
    std::cin.ignore(); // bez sita neatstrādāja inputs
    inputToMatrix(matrica);

    std::cout << "Matrica parasta: \n";
    printState(matrica);
    keyExpansion(masterKey, w);
    addRoundKey(matrica, w, 0);

    do{
    switch(izvele)
    {
    case 1: {// šifrēšana
    
        for (int round = 1; round <= 9; round++) {
            subBytes(matrica);
            shiftRows(matrica);
            mixColumns(matrica);
         addRoundKey(matrica, w, round);  // 1-9 raunds
        }

        subBytes(matrica);                   // pedeja raunda nav mixColumns
        shiftRows(matrica);
        addRoundKey(matrica, w, 10);
        std::cout << '\n';
        std::cout << "Matrica šifrēta: \n";
        printState(matrica); std::cout << "\n";
        matrixToHEXString(matrica);
        std::cin >> izvele;
        break;
    }
    case 2: {//atšifrēšana
    std::string hexstring;
    std::cin >> hexstring;
            hexToMatrix(matrica,hexstring);
            addRoundKey(matrica, w, 10);
        for(int invRound = 9; invRound >= 1; invRound--){
                invShiftRows(matrica);
                invSubBytes(matrica);
                addRoundKey(matrica, w, invRound);
                invMixColumns(matrica);
        }
                invShiftRows(matrica); 
                invSubBytes(matrica); 
                addRoundKey(matrica, w, 0);
                std::cout << "Matrica atsifreta: \n";
                printState(matrica); std::cout << "\n";
                matrixToString(matrica);
                std::cin >> izvele;
        break;
    }
    case 3:{ // debug
    
        for (int round = 1; round <= 9; round++) {
            subBytes(matrica);
            shiftRows(matrica);
            mixColumns(matrica);
         addRoundKey(matrica, w, round);  // 1-9 raunds
        }

        subBytes(matrica);                   // pedeja raunda nav mixColumns
        shiftRows(matrica);
        addRoundKey(matrica, w, 10);
        std::cout << '\n';
        std::cout << "Matrica šifrēta: \n";
        printState(matrica);
        izvele = 2;
        break;
    }
    default:{
        std::cout << "nothing" << std::endl;
        break;
    }
    }
    }while (izvele != 10000);
	 return 0;
}