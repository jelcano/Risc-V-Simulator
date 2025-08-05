#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <bitset>
#include <sstream>
using namespace std;


// Global PC variable
int pc = 0;
// int next_pc = 0;
int branch_target = 0;
vector<string> program;

// Global variables for execute
int alu_result = 0;
int alu_zero = 0;
int rf[32] = {0}; // Register file
int rd_dec = 0; // Destination register index
int rd_value = 0; // Value of rd register
int rs1_value = 0; // Value of rs1 register
int rs2_value = 0; // Value of rs2 register
int imm_value = 0; // Immediate value
string instruction;
string FetchedInstruction; 


//Global Variables for mem
int d_mem[32] = {0}; // Data memory
int mem_result = 0;

//Global Variables for writeback
int total_clock_cycles = 0; 

// Control signals
bool RegWrite = 0;
bool MemRead = 0;
bool MemWrite = 0;
bool Branch = 0;
bool ALUSrc = 0;  
bool MemToReg = 0; 
int ALUOp = 0;  

string intToHex(int value) {
    stringstream ss;
    ss << "0x" << hex << value;
    return ss.str();
}

int binaryToDecimal(string bin){
    return stoi(bin, nullptr, 2);
}

string getRegister(int num){
    return "x" + to_string(num);
}
//Function to read file and load instructions into the program vector
void read(const string& fileName) {
    ifstream programFile(fileName);  // Open the file
    // vector<string> program;

    // Read the instructions into a vector
    if (programFile.is_open()) {
        while (getline(programFile, instruction)) {
            program.push_back(instruction);
        }
        programFile.close();
    } else {
        cerr << "Error: Could not open file." << endl;
        return;
    }
}

// Fetch Function
void Fetch() {
    if (pc / 4 < program.size()) {
        FetchedInstruction = program[pc / 4];
        cout << "Fetched Instruction: " << FetchedInstruction << endl;
        cout << "PC: " << intToHex(pc) << endl;
    } else {
        cout << "Program ended." << endl;
    }
}




// Execute function 
void Execute() {
    int alu_input2 = ALUSrc ? imm_value : rs2_value;  // ALUSrc picks second ALU input

    if (instruction == "JAL") {
        alu_result = pc + 4;
        branch_target = pc + imm_value;
        cout << "JAL: Jumping to " << branch_target << endl;
        pc = branch_target;
    }
    else if (instruction == "JALR") {
        alu_result = pc + 4;
        branch_target = (rs1_value + imm_value) & ~1;
        cout << "JALR: Jumping to " << branch_target << endl;
        pc = branch_target;
    }
    else if (Branch == 1) {
        // Branch-type instruction (e.g., BEQ)
        if (ALUOp == 1) { // ALUOp==1 means Branch comparison
            alu_result = rs1_value - rs2_value;  // for BEQ, compare rs1 - rs2
            branch_target = pc + imm_value;
            if (alu_result == 0) {  // BEQ: branch if equal
                cout << "Branch taken to address " << branch_target << endl;
                pc = branch_target;
            } else {
                cout << "Branch not taken" << endl;
                pc += 4;
            }
        }
    }
    else {
        // Normal ALU operations (ADD, SUB, etc.)
        if (ALUOp == 0) { 
            alu_result = rs1_value + alu_input2;  // For LW, SW
        }
        else if (ALUOp == 2) {
            if (instruction == "ADD" || instruction == "ADDI") {
                alu_result = rs1_value + alu_input2;
            }
            else if (instruction == "SUB") {
                alu_result = rs1_value - alu_input2;
            }
            else if (instruction == "OR") {
                alu_result = rs1_value | alu_input2;
            }
        }
        pc += 4;  // Default move to next instruction
    }
    cout << "ALU result: " << alu_result << endl;
    cout << "Next PC: " << intToHex(pc) << endl;
}





// Mem() function that handles load and store instructions
void Mem() {
    int address = rs1_value + imm_value;  // Calculate memory address (rs1 + imm)

    if (MemRead) {
        // Perform memory read
        if (address / 4 < 32) {
            mem_result = d_mem[address / 4];  // Load word
            cout << "Mem(): Loaded data " << mem_result << " from memory address " << address << endl;
        } else {
            cout << "Mem(): Error - Memory read out of bounds." << endl;
        }
    } 
    else if (MemWrite) {
        // Perform memory write
        if (address / 4 < 32) {
            d_mem[address / 4] = rs2_value;  // Store word
            cout << "Mem(): Stored data " << rs2_value << " to memory address " << address << endl;
        } else {
            cout << "Mem(): Error - Memory write out of bounds." << endl;
        }
    }
}

// WriteBack function to write data into the register file
void WriteBack() {
    // int rd_dec = binaryToDecimal(FetchedInstruction.substr(FetchedInstruction.length() - 12, 5));  // Extract rd

    if (RegWrite) {
        if (MemToReg) {
            // Write memory-loaded data to register
            rf[rd_dec] = mem_result;
            cout << "WriteBack(): Loaded memory value " << mem_result << " into x" << rd_dec << endl;
        } else {
            // Write ALU result to register
            rf[rd_dec] = alu_result;
            cout << "WriteBack(): Wrote ALU result " << intToHex(alu_result) << " into x" << rd_dec << endl;
        }
    } else {
        cout << "WriteBack(): No write-back needed for instruction: " << instruction << endl;
    }

    total_clock_cycles++;
    cout << "Total clock cycles: " << total_clock_cycles << "\n" << endl;
}

void ControlUnit(string opcode) {
    // Reset all control signals first
    RegWrite = 0;
    MemRead = 0;
    MemWrite = 0;
    Branch = 0;
    ALUSrc = 0;
    MemToReg = 0;
    ALUOp = 0;
    // Set control signals based on opcode
    if (opcode == "0000011") {  // Load instructions 
        RegWrite = 1;        
        MemRead = 1;        
        ALUSrc = 1;          
        MemToReg = 1;        
        ALUOp = 0;           
    }
    else if (opcode == "0100011") {  // Store instructions 
        MemWrite = 1;         
        ALUSrc = 1;           
        ALUOp = 0;            
    }
    else if (opcode == "1100011") {  // Branch instructions 
        Branch = 1;          
        ALUOp = 1;           
    }
    else if (opcode == "0010011") {  // I-type and R-type 
        RegWrite = 1;        
        ALUSrc = 1;          
        ALUOp = 2;          
    }
    else if (opcode == "0110011") {  // R-type instructions 
        RegWrite = 1;        
        ALUSrc = 0;          
        ALUOp = 2;           
    }
    else if (opcode == "1101111") {  // JAL (Jump and Link)
        RegWrite = 1;        
        ALUOp = 0;          
    }
    else if (opcode == "1100111") {  // JALR instruction
        RegWrite = 1;  
        ALUSrc = 1;    
        ALUOp = 0;     
    }
    else {
        cout << "Error: Unknown opcode!" << endl;
    }
}


//Function to decode the instruction and set control signals
void decode(){

    string input = FetchedInstruction; // Fetch the instruction from the program vector
    // cout << "Instruction fetched: " << input << endl;
    // cout << "Enter an instruction:";
    // cin >> input;

    int len = input.length()-1; //The string has a newline character at the end
    string opcode = input.substr(len-7, 7);
    // cout << opcode << endl;
    ControlUnit(opcode); // Call control unit to set control signals based on opcode

    //Check I-type instruction
    if (opcode == "0000011"){
        string funct3 = input.substr(len-15, 3);
        string funct7 = input.substr(len-32, 7);

        string rs1_bin = input.substr(len-20, 5);
        string rd_bin = input.substr(len-12, 5);

        rd_dec = binaryToDecimal(rd_bin);
        int rs1_dec = binaryToDecimal(rs1_bin);
        //Update register values
        rd_value = rf[rd_dec]; // Get the value of rd register
        rs1_value = rf[rs1_dec]; // Get the value of rs1 register
        //Get register
        string rd = getRegister(rd_dec);
        string rs1 = getRegister(rs1_dec);
        //Get immediate
        string imm_bin = input.substr(len-32, 12);
        int imm_dec = binaryToDecimal(imm_bin);
        imm_value = imm_dec; // Store immediate value for Execute function

        //Get Instruction
        if(funct3 == "000"){
            instruction = "LB";
        }
        else if(funct3 == "001"){
            instruction = "LH";
        }
        else if(funct3 == "010"){
            instruction = "LW";
        }
        cout << "I-type";
        cout << "\n" + instruction + " " + rd + ", " + to_string(imm_dec) + "(" + rs1 + ")" << endl;
    }
    else if (opcode == "0010011"){
        string funct3 = input.substr(len-15, 3);
        string funct7 = input.substr(len-32, 7);

        string rs1_bin = input.substr(len-20, 5);
        string rd_bin = input.substr(len-12, 5);

        string imm_bin = input.substr(len-32, 12);


        rd_dec = binaryToDecimal(rd_bin);
        int rs1_dec = binaryToDecimal(rs1_bin);
        //Update register values
        rd_value = rf[rd_dec]; // Get the value of rd register
        rs1_value = rf[rs1_dec]; // Get the value of rs1 register
        //Get immediate
        int imm_dec = binaryToDecimal(imm_bin);
        imm_value = imm_dec; // Store immediate value for Execute function

        if (imm_bin[0] == '1'){
            imm_dec -= (1 << 12);
        }

        //Get register
        string rd = getRegister(rd_dec);
        string rs1 = getRegister(rs1_dec);

        //Get Instruction
        if(funct3 == "000"){
            instruction = "ADDI";
        }
        else if(funct3 == "001"){
            instruction = "SLLI";
        }
        else if(funct3 == "010"){
            instruction = "SLTI";
        }
        else if(funct3 == "011"){
            instruction = "SLTIU";
        }
        else if(funct3 == "100"){
            instruction = "XORI";
        }
        else if(funct3 == "101"){
            if(funct7 == "0000000"){
                instruction = "SRLI";
            }
            else if(funct7 == "0100000"){
                instruction = "SRAI";
            }
        }
        else if(funct3 == "110"){
            instruction = "ORI";
        }
        else if(funct3 == "111"){
            instruction = "ANDI";
        }

        

        //Output instruction
        cout << "\n" + imm_bin;
        cout << "\n" + instruction + " " + rd + ", " + rs1 + ", " + to_string(imm_dec) << endl;
        cout << "I-type";

    }
    // I-type instruction for JALR
else if (opcode == "1100111") {
    cout << "I-type (JALR)";
    instruction = "JALR";

    string rd_bin = input.substr(len-12, 5);
    string rs1_bin = input.substr(len-20, 5);
    string imm_bin = input.substr(len-32, 12);

    rd_dec = binaryToDecimal(rd_bin);
    int rs1_dec = binaryToDecimal(rs1_bin);
    int imm_dec = binaryToDecimal(imm_bin);

    if (imm_bin[0] == '1') {  
        imm_dec -= (1 << 12); // Sign extension
    }

    // Set values
    rd_value = rf[rd_dec];
    rs1_value = rf[rs1_dec];
    imm_value = imm_dec;

    cout << "\n" << instruction << " x" << rd_dec << ", x" << rs1_dec << ", " << imm_dec << endl;
}


    // Check R-type instruction
    else if(opcode == "0110011"){
        cout <<"R-type";
        string funct3 = input.substr(len-15, 3);
        string funct7 = input.substr(len-32, 7);

        string rd_bin = input.substr(len-12, 5);
        string rs1_bin = input.substr(len-20, 5);
        string rs2_bin = input.substr(len-25, 5);


        //Get register
        rd_dec = binaryToDecimal(rd_bin);
        int rs1_dec = binaryToDecimal(rs1_bin);
        int rs2_dec = binaryToDecimal(rs2_bin);
        //Update register values
        rd_value = rf[rd_dec]; // Get the value of rd register
        rs1_value = rf[rs1_dec]; // Get the value of rs1 register
        rs2_value = rf[rs2_dec]; // Get the value of rs2 register
    

        string rd = getRegister(rd_dec);
        string rs1 = getRegister(rs1_dec);
        string rs2 = getRegister(rs2_dec);

        //Get Instruction
        if(funct3 == "000"){
            if(funct7 == "0000000"){
                instruction = "ADD";
            }
            else if(funct7 == "0100000"){
                instruction = "SUB";
            }
        }
        else if(funct3 == "001"){
            if(funct7 == "0000000"){
                instruction = "SLL";
            }
        }
        else if(funct3 == "010"){
            if(funct7 == "0000000"){
                instruction = "SLT";
            }
        }
        else if(funct3 == "011"){
            if(funct7 == "0000000"){
                instruction = "SLTU";
            }
        }
        else if(funct3 == "100"){
            if(funct7 == "0000000"){
                instruction = "XOR";
            }
        }
        else if(funct3 == "101"){
            if(funct7 == "0000000"){
                instruction = "SRL";
            }
            else if(funct7 == "0100000"){
                instruction = "SRA";
            }
        }
        else if(funct3 == "110"){
            if(funct7 == "0000000"){
                instruction = "OR";
            }
        }
        else if(funct3 == "111"){
            if(funct7 == "0000000"){
                instruction = "AND";
            }
        }
        else
        //Output instruction
 
        cout << "\n" + instruction + " " + rd + ", " + rs1 + ", " + rs2 << endl;


    }
    
    // Check S-type instruction
    else if(opcode == "0100011"){
        cout <<"S-type";
        string funct3 = input.substr(len-15, 3);

        //Get register
        string rs1_bin = input.substr(len-20, 5);
        string rs2_bin = input.substr(len-25, 5);

        int rs1_dec = binaryToDecimal(rs1_bin);
        int rs2_dec = binaryToDecimal(rs2_bin);
        //Update register values
        rs1_value = rf[rs1_dec]; // Get the value of rs1 register
        rs2_value = rf[rs2_dec]; // Get the value of rs2 register

        string rs1 = getRegister(rs1_dec);
        string rs2 = getRegister(rs2_dec);

        //Get immediate
        string imm_upper = input.substr(len - 32, 7);
        string imm_lower = input.substr(len - 12, 5);
        string imm_bin = imm_upper + imm_lower;

        // cout << "\n" + imm_bin;

        int imm_dec = binaryToDecimal(imm_bin);
        imm_value = imm_dec; // Store immediate value for Execute function

        // cout << "\n" << to_string(imm_dec);
    
        if(imm_bin[0] == '1'){
            imm_dec -= (1 << 12);
        }

        //Get Instruction
        if(funct3 == "000"){
            instruction = "SB";
        }
        else if(funct3 == "001"){
            instruction = "SH";
        }
        else if(funct3 == "010"){
            instruction = "SW";
        }


        cout << "\n" << instruction << " " << rs2 << ", " << imm_dec << "(" << rs1 << ")" << endl;
    }   

    //Check SB-type instruction
    else if(opcode =="1100011"){
        cout << "SB-type";
        string funct3 = input.substr(len-15, 3);
        //Get register
        string rs1_bin = input.substr(len-20, 5);
        string rs2_bin = input.substr(len-25, 5);

        int rs1_dec = binaryToDecimal(rs1_bin);
        int rs2_dec = binaryToDecimal(rs2_bin);

        //Update register values
        rs1_value = rf[rs1_dec]; // Get the value of rs1 register
        rs2_value = rf[rs2_dec]; // Get the value of rs2 register

        string rs1 = getRegister(rs1_dec);
        string rs2 = getRegister(rs2_dec);
        //Get immediate
        string imm_12 = input.substr(len - 32, 1);  
        string imm_10_5 = input.substr(len - 31, 6);  
        string imm_4_1 = input.substr(len - 12, 4);  
        string imm_11 = input.substr(len - 8, 1);  
        
        string imm_bin = imm_12 + imm_11 + imm_10_5 + imm_4_1 + '0';  // Concatenate immediate bits
        if (imm_bin[0] == '1') {  
            while (imm_bin.length() < 32) {
                imm_bin = '1' + imm_bin;  // Pad with leading ones
            }
        } else {
            while (imm_bin.length() < 32) {
                imm_bin = '0' + imm_bin;  // Pad with leading zeros
            }
        }
        // cout << "\n" + imm_bin;
        int imm_dec = binaryToDecimal(imm_bin);
        imm_value = imm_dec; // Store immediate value for Execute function
        
        
        //Get instruction
        if(funct3 == "000"){
            instruction = "BEQ";
        }
        else if(funct3 == "001"){
            instruction = "BNE";
        }
        else if(funct3 == "100"){
            instruction = "BLT";
        }
        else if(funct3 == "101"){
            instruction = "BGE";
        }
         



        cout << "\n" << instruction << " " << rs1 << ", " << rs2 << ", " << imm_dec << endl;
    }

    //UJ-type instruction
    else if(opcode =="1101111"){
        cout << "UJ-type";

        instruction = "JAL";
        //Get register
        string rd_bin = input.substr(len-12, 5);

        rd_dec = binaryToDecimal(rd_bin);

        //Update register values
        rd_value = rf[rd_dec]; // Get the value of rd register
        string rd = getRegister(rd_dec);
        //Get immediate
        string imm_20 = input.substr(len-32, 1);
        string imm_10_1 = input.substr(len-31, 10);
        string imm_11 = input.substr(len-21, 1);
        string imm_19_12 = input.substr(len-20, 8);

        string imm_bin = imm_20 + imm_19_12 + imm_11 + imm_10_1 + '0';

        int imm_dec = binaryToDecimal(imm_bin);
        imm_value = imm_dec; // Store immediate value for Execute function

        if(imm_bin[0] == '1'){
            imm_dec -= (1 << 20);
        }

        cout << "\n" << instruction << " " << rd << ", " << imm_dec << endl;

    }
}




int main(){

    string programFileName = "sample_part1.txt"; 

    cout << "Enter the program file name (sample_part1.txt or sample_part2.txt): ";
    cin >> programFileName;

    if (programFileName == "sample_part1.txt"){
        rf[1] = 32;
        rf[2] = 5;
        rf[10] = 112;
        rf[11] = 4;

        d_mem[112/4] = 5;
        d_mem[116/4] = 16;
         }
    if (programFileName == "sample_part2.txt"){
        rf[8] = 32;
        rf[10] = 5;
        rf[11] = 2;
        rf[12] = 10;
        rf[13] = 15;
         }
    read(programFileName); 
    while(true){
        Fetch(); // Call Fetch() to get the instruction
        decode();
        Execute();
        Mem();
        WriteBack();
        if (pc / 4 >= program.size()){
            cout << "Program ended." << endl;
            break; // Exit loop if no more instructions
        }
    }
    return 0;
}