/*
unused, probably will be removed



#pragma once

#include "fac.hpp"
#include "sdc.hpp"

namespace diramo{
 namespace MDI_Mux{

//TODO singleton??
class Configurator{
	diramo::fac_descriptor channel;
	diramo::service_descriptor sds; //TODO ezeket SDI-on kellene szerintem megkapni, és ez a szoftver csak válogatna közülük, hogy melyik kerüljön bele a kimeneti MDI-ba. Lehetne az a default algoritmus, hogy az első 4 szolgáltatást beleteszi, később ha lesz webes UI, akkor ott lehetne válogatni.
	diramo::SDC sdc;

public:	
	Configurator(){
		channel.MSC_mode = QAM16;
		channel.number_of_services = N_0_audio_1_data;
	}

	const auto& getFAC() {return fac;}
};

}}
*/