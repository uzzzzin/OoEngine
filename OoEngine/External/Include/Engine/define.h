#pragma once

#define SINGLETON(classtype)  	private:\
								classtype();\
								~classtype();\
							friend class CSingleton<classtype>;