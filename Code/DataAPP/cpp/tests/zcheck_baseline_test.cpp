#include "rhxregisters.h"
#include <iostream>
#include <vector>

int main()
{
    // Exercise the real command generator without a controller or USB access.
    for (auto type : {ControllerRecordUSB2, ControllerRecordUSB3}) {
        for (double rate : {1000.0, 1250.0, 1500.0, 2000.0, 2500.0, 3000.0,
                            3333.0, 4000.0, 5000.0, 6250.0, 8000.0, 10000.0,
                            12500.0, 15000.0, 20000.0, 25000.0, 30000.0}) {
            RHXRegisters registers(type, rate);
            std::vector<unsigned int> commands;
            const int length = registers.createCommandListZcheckDac(commands, 0.0, 0.0);
            if (length <= 0 || static_cast<size_t>(length) != commands.size())
                return 1;
            // RHD register 6 is the impedance DAC; 128 is its DC baseline.
            const auto expected = registers.createRHXCommand(RHXRegisters::RHXCommandRegWrite, 6, 128);
            for (auto command : commands)
                if (command != expected) return 2;
        }
    }
    std::cout << "Baseline commands valid at all supported sampling rates.\n";
    return 0;
}
