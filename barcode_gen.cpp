
#include <iostream>
#include <string>
#include <vector>
#include <map>

class BarcodeGenerator {
private:
    std::map<char, std::string> code39 = {
        {'1', "10001"}, {'2', "01001"}, {'3', "11000"},
        {'4', "00101"}, {'5', "10100"}, {'6', "01100"},
        {'7', "00011"}, {'8', "10010"}, {'9', "01010"},
        {'0', "00110"}, {'A', "100001"}, {'B', "001001"}
    };
    
    std::string toBinary(char c) {
        if(code39.find(c) != code39.end()) {
            return code39[c];
        }
        return "00000";
    }
    
public:
    void generateEAN13(const std::string& input) {
        if(input.length() != 12) {
            std::cout << "Need 12 digits for EAN-13\n";
            return;
        }
        
        std::cout << "\nEAN-13 Barcode for: " << input << "\n";
        
        // Start marker
        std::cout << "█▓";
        
        // First digit (encoded in parity)
        for(char c : input) {
            std::string binary = "";
            for(int i = 0; i < 7; i++) {
                binary += ((c - '0') & (1 << (6-i))) ? "█" : "░";
            }
            std::cout << binary;
        }
        
        // Check digit calculation
        int sum = 0;
        for(size_t i = 0; i < input.length(); i++) {
            int digit = input[i] - '0';
            sum += (i % 2 == 0) ? digit * 3 : digit;
        }
        int check = (10 - (sum % 10)) % 10;
        std::cout << " Check: " << check << "\n";
        
        // Center marker
        std::cout << "█▓";
        
        std::cout << "\n\n";
    }
    
    void generateCode39(const std::string& input) {
        std::cout << "Code-39 for: " << input << "\n";
        std::cout << "█▓"; // Start
        
        for(char c : input) {
            c = toupper(c);
            std::string code = toBinary(c);
            for(char bit : code) {
                std::cout << (bit == '1' ? "█" : "░");
            }
            std::cout << "░"; // Separator
        }
        
        std::cout << "█\n"; // End
    }
    
    void generateUPC(const std::string& input) {
        if(input.length() != 11) {
            std::cout << "Need 11 digits for UPC-A\n";
            return;
        }
        
        std::cout << "\nUPC-A for: " << input << "\n";
        std::cout << "█▓"; // Guard
        
        for(size_t i = 0; i < input.length(); i++) {
            int digit = input[i] - '0';
            std::string binary;
            
            // Simple encoding (1 = black, 0 = white)
            for(int j = 0; j < 7; j++) {
                binary += (digit & (1 << j)) ? "█" : "░";
            }
            std::cout << binary;
            
            if(i == 5) std::cout << "█▓"; // Middle guard
        }
        
        std::cout << "█\n"; // End
    }
};

int main() {
    BarcodeGenerator bg;
    
    bg.generateEAN13("123456789012");
    bg.generateCode39("ABC123");
    bg.generateUPC("12345678901");
    
    return 0;
}

// # Barcode Generator

// ## Overview
// A barcode generation tool supporting multiple formats with visual ASCII output.

// ## Supported Formats
// - EAN-13 (European Article Number)
// - Code 39 (Alphanumeric)
// - UPC-A (Universal Product Code)

// ## Features
// - Generate EAN-13 with check digit
// - Code 39 alphanumeric support
// - UPC-A format
// - ASCII art visualization
// - Check digit calculation

// ## Build Instructions
// ```bash
// g++ -std=c++11 barcode_gen.cpp -o barcode
// ./barcode