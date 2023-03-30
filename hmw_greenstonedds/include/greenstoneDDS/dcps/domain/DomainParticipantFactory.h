/**
*Author: zz
*Date: 2020/12/13
*Desc:
*/
#ifndef __GSTONE_DOMAINPARTICIPANTFACTORY_API_H
#define __GSTONE_DOMAINPARTICIPANTFACTORY_API_H
#include "../core/CoreTypes.h"
#include "DomainParticipant.h"
#include "DomainParticipantListener.h"
#include "DomainParticipantQos.h"
#include "DomainParticipantFactoryQos.h"
#include <thread>
#include <set>
#include <mutex>
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
	namespace domain
	{
		class GS_DDS4CPP_API DomainParticipantFactory
		{
		public:
			typedef dds::domain::DomainParticipantQos DomainParticipantQos;
			typedef dds::domain::DomainParticipantFactoryQos DomainParticipantFactoryQos;
		public:
			static DomainParticipantFactory* get_instance();
		public:
			DomainParticipant *create_participant(const DDS::DomainId_t _dmainId);
			DomainParticipant *create_participant(const DDS::DomainId_t _domainId,
				DomainParticipantQos &_qos,
				DomainParticipantListener *_listener,
				DDS::StatusMask _mask);
			DDS::ReturnCode_t delete_participant(DomainParticipant *_domainParticipant);
			DomainParticipant *lookup_participant(const DDS::DomainId_t _domainId);
			DDS::ReturnCode_t set_default_participant_qos(DomainParticipantQos &_qos);
			DDS::ReturnCode_t get_default_participant_qos(DomainParticipantQos &_qos);
			DDS::ReturnCode_t set_qos(const DomainParticipantFactoryQos &_qos);
			DDS::ReturnCode_t get_qos(DomainParticipantFactoryQos &_qos);
		protected:
			virtual ~DomainParticipantFactory();
		private:
			DomainParticipantFactory();
			std::thread StateThread;
			std::mutex mtx_dps;
			std::set<std::shared_ptr<dds::domain::DomainParticipant>> m_DomainParticipantSet;
		
		protected:
			//
			DomainParticipantQos *default_participant_qos_;
			DomainParticipantFactoryQos *participant_factory_qos_;
		private:
			//get netcard ip list from qos
			GS_BOOL get_unicastlocatorlist(const DomainParticipantQos &qos);
		};
	}
}

__GS_DDS4CPP_END_DECLS

#endif//__GSTONE_DOMAINPARTICIPANTFACTORY_API_H