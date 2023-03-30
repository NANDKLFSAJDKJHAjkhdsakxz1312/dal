#ifndef __ANNOTATION_DESCRIPTOR_FACTORY_H__
#define __ANNOTATION_DESCRIPTOR_FACTORY_H__

#include <vector>
#include <mutex>

#include "gs_dds_def.h"
#include "AnnotationDescriptor.h"
#include "TypeKind.h"

namespace dds {
    namespace xtypes {
        class GS_DDS4CPP_API AnnotationDescriptorFactory
        {
        protected:
            AnnotationDescriptorFactory();
        public:
            ~AnnotationDescriptorFactory();

            static AnnotationDescriptorFactory* get_instance();
            static ReturnCode_t delete_instance();

            AnnotationDescriptor* create_annotation_descriptor(const std::string& annotation_kind);
            std::shared_ptr<AnnotationDescriptor> create_annotation_descriptor_with_key();
            ReturnCode_t delete_annotation_descriptor(AnnotationDescriptor* annotation_descriptor);
        private:
            mutable std::recursive_mutex MutexAnnotationDescriptors_;
        protected:
            std::vector<AnnotationDescriptor*> annotation_descriptor_created_;
        };
    }
}












#endif