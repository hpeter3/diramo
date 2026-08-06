#include <iostream>
#include <vector>

#include "../../config/Configurator.hpp"
//#include "DCPLayer.hpp"
//#include "Mux.hpp"

/*
    -Wstringop-overflow warning in the boost lib
    disappears with -O0, GCC issue
    
    g++ -std=c++23 -O2 -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow -Wcast-align -Wcast-qual -Wold-style-cast -Wformat=2 -Wundef -Wnull-dereference -Wdouble-promotion -Wimplicit-fallthrough -Wmissing-declarations -Wredundant-decls -Wlogical-op -Wduplicated-cond -Wduplicated-branches -Wuseless-cast -Woverloaded-virtual -Wnon-virtual-dtor -Wzero-as-null-pointer-constant -Wextra-semi -fsanitize=undefined test_Configurator.cpp ../../config/Configurator.cpp -lboost_json
*/

int main() {
	// while loop??
	try {
		const diramo::DRMConfig config = diramo::Configurator::load("../../config/config.json"); // TODO: ""./test_Configurator config.json" !
		/*
		THIS IS A MOCK, NOT A REAL CODE FOR NOW!!!!
		TODO: Mux
		diramo::Mux mux(config);

		const auto frame = mux.buildFrame(0);
		std::vector<std::uint8_t> packet;
		DCPLayer dcpLayer;
		dcpLayer.AFPacketGenerator(packet, frame, 0);

		std::cout << "Built AF packet with " << packet.size() << " bytes" << std::endl;
		*/
		// do change the JSON config to test!
		std::cout << "Loaded " << config.fac.services.size() << " service(s) from " << config.mdiURI << std::endl;
		std::cout << "Test Robustness Mode: " << static_cast<int>(config.channelParameters.robustnessMode) << std::endl;
		std::cout << "Test Spectrum Occupancy: " << static_cast<int>(config.channelParameters.spectrumOccupancy) << std::endl;
		std::cout << "Test Interleaver Depth: " << static_cast<int>(config.channelParameters.interleaverDepth) << std::endl;
		std::cout << "Test MSC Mode: " << static_cast<int>(config.channelParameters.mscMode) << std::endl;
		std::cout << "Test SDC Mode: " << static_cast<int>(config.channelParameters.sdcMode) << std::endl;

		return 0;
	} catch (const std::exception& error) {
		std::cerr << error.what() << std::endl;
		return 1;
	}

}
