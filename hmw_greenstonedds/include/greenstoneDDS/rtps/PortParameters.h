/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_PORTPARAMETERS_API_H
#define __GSTONE_PORTPARAMETERS_API_H

//#include "../../basetypes/BaseType.h"
#include <iostream>
#include <string>

#include "basetypes/OsTypes.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

class GS_DDS4CPP_API PortParameters
{
public:
    PortParameters()
        : portBase(7400),
          domainIDGain(250),
          participantIDGain(2),
          offsetd0(0),
          offsetd1(10),
          offsetd2(1),
          offsetd3(11)
    {}

    virtual ~PortParameters(){}

    bool operator==(const PortParameters& b) const
    {
        return (this->portBase == b.portBase) &&
               (this->domainIDGain == b.domainIDGain) &&
               (this->participantIDGain == b.participantIDGain) &&
               (this->offsetd0 == b.offsetd0) &&
               (this->offsetd1 == b.offsetd1) &&
               (this->offsetd2 == b.offsetd2) &&
               (this->offsetd3 == b.offsetd3);
    }

    inline UINT32_T getMulticastPort(UINT32_T domainId) const
    {
		UINT32_T port = portBase + domainIDGain * domainId + offsetd0;

        if (port > 65535)
        {

            std::cout << "Calculated port number is too high. Probably the domainId is over 232 "
                << "or portBase is too high." << std::endl;
            std::cout.flush();
            exit(EXIT_FAILURE);
        }

        return port;
    }

    inline UINT32_T getUnicastPort(UINT32_T domainId, UINT32_T RTPSParticipantID) const
    {
		UINT32_T port = portBase + domainIDGain * domainId + offsetd1	+ participantIDGain * RTPSParticipantID;

        if (port > 65535)
        {

            std::cout << "Calculated port number is too high. Probably the domainId is over 232, there are "
                << "too much participants created or portBase is too high." << std::endl;
            std::cout.flush();
            exit(EXIT_FAILURE);
        }

        return port;
    }

	inline UINT32_T getUserTrafficUnicastPort(UINT32_T domainId, UINT32_T RTPSParticipantID) const
	{
		UINT32_T port = portBase + domainIDGain * domainId + offsetd3 + participantIDGain * RTPSParticipantID;

		if (port > 65535)
		{

			std::cout << "Calculated port number is too high. Probably the domainId is over 232, there are "
				<< "too much participants created or portBase is too high." << std::endl;
			std::cout.flush();
			exit(EXIT_FAILURE);
		}

		return port;
	}

	inline UINT32_T getUserTrafficMulticastPort(UINT32_T domainId, UINT32_T RTPSParticipantID) const
	{
		UINT32_T port = portBase + domainIDGain * domainId + offsetd2;

		if (port > 65535)
		{

			std::cout << "Calculated port number is too high. Probably the domainId is over 232, there are "
				<< "too much participants created or portBase is too high." << std::endl;
			std::cout.flush();
			exit(EXIT_FAILURE);
		}

		return port;
	}

public:
    //!PortBase, default value 7400.
    uint16_t portBase;
    //!DomainID gain, default value 250.
    uint16_t domainIDGain;
    //!ParticipantID gain, default value 2.
    uint16_t participantIDGain;
    //!Offset d0, default value 0.
    uint16_t offsetd0;
    //!Offset d1, default value 10.
    uint16_t offsetd1;
    //!Offset d2, default value 1.
    uint16_t offsetd2;
    //!Offset d3, default value 11.
    uint16_t offsetd3;
};

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_PORTPARAMETERS_API_H*/
