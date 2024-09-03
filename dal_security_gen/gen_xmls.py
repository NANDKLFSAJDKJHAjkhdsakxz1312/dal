import sys
import os

# Define the function for generating governance.xml and permissions.xml
def gen_fastdds_gov_and_perms(domain_id, topic_names, output_doc):
    """
    Generate governance.xml and permissions.xml files based on the provided parameters.
    """
    # Define the XML template for governance.xml
    governance_xml_template = """<dds xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"
    xsi:noNamespaceSchemaLocation="omg_shared_ca_domain_governance.xsd">
    <domain_access_rules>
        <domain_rule>
            <domains>
{domains_content_gov}
            </domains>
            <allow_unauthenticated_participants>false</allow_unauthenticated_participants>
            <enable_join_access_control>true</enable_join_access_control>
            <discovery_protection_kind>ENCRYPT</discovery_protection_kind>
            <liveliness_protection_kind>ENCRYPT</liveliness_protection_kind>
            <rtps_protection_kind>ENCRYPT</rtps_protection_kind>
            <topic_access_rules>
{topic_rules_content}
            </topic_access_rules>
        </domain_rule>
    </domain_access_rules>
    </dds>"""

    # Define the XML template for permissions.xml
    permissions_xml_template = """<dds xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"
    xsi:noNamespaceSchemaLocation="http://www.omg.org/spec/DDS-Security/20170801/omg_shared_ca_permissions.xsd">
    <permissions>
        <grant name="ForAnyDomainParticipant">
            <subject_name>emailAddress=dal@bst.com, CN=AnyDomainParticipant, O=bst, ST=Sichuan, C=CN</subject_name>
            <validity>
                <not_before>2020-06-01T13:00:00</not_before>
                <not_after>2120-06-01T13:00:00</not_after>
            </validity>
            <allow_rule>
                <domains>
{domains_content_per}
                </domains>
                <publish>
                    <topics>
{publish_topics_content}
                    </topics>
                </publish>
                <subscribe>
                    <topics>
{subscribe_topics_content}
                    </topics>
                </subscribe>
            </allow_rule>
            <default>DENY</default>
        </grant>
    </permissions>
    </dds>"""

    # Determine domains_content_gov based on domain_id
    if '-' in domain_id:
        min_id, max_id = domain_id.split('-')
        domains_content_gov = f"""                <id_range>
                    <min>{min_id}</min>
                    <max>{max_id}</max>
                </id_range>"""
        domains_content_per = f"""                    <id_range>
                        <min>{min_id}</min>
                        <max>{max_id}</max>
                    </id_range>"""
    else:
        domains_content_gov = f"""                <id_range>
                    <id>{domain_id}</id>
                </id_range>"""
        domains_content_per = f"""                    <id_range>
                        <id>{domain_id}</id>
                    </id_range>"""

    # Generate topic_rules_content for governance.xml
    topic_rules_content = '\n'.join(
        f"""                <topic_rule>
                    <topic_expression>{topic_name}</topic_expression>
                    <enable_discovery_protection>true</enable_discovery_protection>
                    <enable_liveliness_protection>false</enable_liveliness_protection>
                    <enable_read_access_control>true</enable_read_access_control>
                    <enable_write_access_control>true</enable_write_access_control>
                    <metadata_protection_kind>ENCRYPT</metadata_protection_kind>
                    <data_protection_kind>ENCRYPT</data_protection_kind>
                </topic_rule>""" for topic_name in topic_names
    )

    # Generate publish and subscribe topics content for permissions.xml
    publish_topics_content = '\n'.join(
        f"""                        <topic>{topic_name}</topic>""" for topic_name in topic_names
    )
    subscribe_topics_content = '\n'.join(
        f"""                        <topic>{topic_name}</topic>""" for topic_name in topic_names
    )

    # Generate governance.xml content
    governance_xml_content = governance_xml_template.format(
        domains_content_gov=domains_content_gov,
        topic_rules_content=topic_rules_content
    )

    # Generate permissions.xml content
    permissions_xml_content = permissions_xml_template.format(
        domains_content_per=domains_content_per,
        publish_topics_content=publish_topics_content,
        subscribe_topics_content=subscribe_topics_content
    )

    # Write governance.xml and permissions.xml to output_doc
    governance_file_path = os.path.join(output_doc, 'Governance.xml')
    permissions_file_path = os.path.join(output_doc, 'Permissions.xml')

    with open(governance_file_path, 'w') as f:
        f.write(governance_xml_content)

    with open(permissions_file_path, 'w') as f:
        f.write(permissions_xml_content)

    # print(f"Generated files:\n- {governance_file_path}\n- {permissions_file_path}")
    print("gen_xmls for fastdds succeed.")

    return True

def gen_cyclonedds_gov_and_perms(domain_id, topic_names, output_doc):
    """
    Generate governance.xml and permissions.xml files based on the provided parameters.
    """
    # Define the XML template for governance.xml
    governance_xml_template = """<?xml version="1.0" encoding=\"utf-8\"?>"
<dds xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"
    xsi:noNamespaceSchemaLocation="https://www.omg.org/spec/DDS-SECURITY/20170901/omg_shared_ca_governance.xsd">
    <domain_access_rules>
        <domain_rule>
            <domains>
{domains_content_gov}
            </domains>
            <allow_unauthenticated_participants>false</allow_unauthenticated_participants>
            <enable_join_access_control>true</enable_join_access_control>
            <discovery_protection_kind>ENCRYPT</discovery_protection_kind>
            <liveliness_protection_kind>ENCRYPT</liveliness_protection_kind>
            <rtps_protection_kind>ENCRYPT</rtps_protection_kind>
            <topic_access_rules>
{topic_rules_content}
            </topic_access_rules>
        </domain_rule>
    </domain_access_rules>
    </dds>"""

    # Define the XML template for permissions.xml
    permissions_xml_template = """<?xml version="1.0" encoding="utf-8" ?>"
<dds xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"
    xsi:noNamespaceSchemaLocation="https://www.omg.org/spec/DDS-SECURITY/20170901/omg_shared_ca_permissions.xsd">
    <permissions>
        <grant name="ForAnyDomainParticipant">
            <subject_name>emailAddress=dal@bst.com,CN=AnyDomainParticipant,O=bst,ST=Sichuan,C=CN</subject_name>
            <validity>
                <not_before>2020-06-01T13:00:00</not_before>
                <not_after>2120-06-01T13:00:00</not_after>
            </validity>
            <allow_rule>
                <domains>
{domains_content_per}
                </domains>
                <publish>
                    <topics>
{publish_topics_content}
                    </topics>
                    <partitions>
                        <partition>*</partition>
                    </partitions>
                </publish>
                <subscribe>
                    <topics>
{subscribe_topics_content}
                    </topics>
                    <partitions>
                        <partition>*</partition>
                    </partitions>
                </subscribe>
            </allow_rule>
            <default>DENY</default>
        </grant>
    </permissions>
</dds>"""

    # Determine domains_content_gov based on domain_id
    if '-' in domain_id:
        min_id, max_id = domain_id.split('-')
        domains_content_gov = f"""                <id_range>
                    <min>{min_id}</min>
                    <max>{max_id}</max>
                </id_range>"""
        domains_content_per = f"""                    <id_range>
                        <min>{min_id}</min>
                        <max>{max_id}</max>
                    </id_range>"""
    else:
        domains_content_gov = f"""                <id_range>
                    <id>{domain_id}</id>
                </id_range>"""
        domains_content_per = f"""                    <id_range>
                        <id>{domain_id}</id>
                    </id_range>"""

    # Generate topic_rules_content for governance.xml
    topic_rules_content = '\n'.join(
        f"""                <topic_rule>
                    <topic_expression>{topic_name}</topic_expression>
                    <enable_discovery_protection>true</enable_discovery_protection>
                    <enable_liveliness_protection>false</enable_liveliness_protection>
                    <enable_read_access_control>true</enable_read_access_control>
                    <enable_write_access_control>true</enable_write_access_control>
                    <metadata_protection_kind>ENCRYPT</metadata_protection_kind>
                    <data_protection_kind>ENCRYPT</data_protection_kind>
                </topic_rule>""" for topic_name in topic_names
    )

    # Generate publish and subscribe topics content for permissions.xml
    publish_topics_content = '\n'.join(
        f"""                        <topic>{topic_name}</topic>""" for topic_name in topic_names
    )
    subscribe_topics_content = '\n'.join(
        f"""                        <topic>{topic_name}</topic>""" for topic_name in topic_names
    )

    # Generate governance.xml content
    governance_xml_content = governance_xml_template.format(
        domains_content_gov=domains_content_gov,
        topic_rules_content=topic_rules_content
    )

    # Generate permissions.xml content
    permissions_xml_content = permissions_xml_template.format(
        domains_content_per=domains_content_per,
        publish_topics_content=publish_topics_content,
        subscribe_topics_content=subscribe_topics_content
    )

    # Write governance.xml and permissions.xml to output_doc
    governance_file_path = os.path.join(output_doc, 'Governance.xml')
    permissions_file_path = os.path.join(output_doc, 'Permissions.xml')

    with open(governance_file_path, 'w') as f:
        f.write(governance_xml_content)

    with open(permissions_file_path, 'w') as f:
        f.write(permissions_xml_content)

    # print(f"Generated files:\n- {governance_file_path}\n- {permissions_file_path}")
    print("gen_xmls for cyclonedds succeed.")

    return True


def gen_rticonnextdds_gov_and_perms(domain_id, topic_names, output_doc):
    """
    Generate governance.xml and permissions.xml files based on the provided parameters.
    """
    # Define the XML template for governance.xml
    governance_xml_template = """<?xml version="1.0" encoding="UTF-8"?>
<dds xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"
    xsi:noNamespaceSchemaLocation="http://community.rti.com/schema/6.1.1/dds_security_permissions.xsd">
    <domain_access_rules>
        <domain_rule>
            <domains>
{domains_content_gov}
            </domains>
            <allow_unauthenticated_participants>FALSE</allow_unauthenticated_participants>
            <enable_join_access_control>TRUE</enable_join_access_control>
            <discovery_protection_kind>ENCRYPT</discovery_protection_kind>
            <liveliness_protection_kind>ENCRYPT</liveliness_protection_kind>
            <rtps_protection_kind>ENCRYPT</rtps_protection_kind>
            <topic_access_rules>
{topic_rules_content}
            </topic_access_rules>
        </domain_rule>
    </domain_access_rules>
    </dds>"""

    # Define the XML template for permissions.xml
    permissions_xml_template = """<?xml version="1.0" encoding="UTF-8"?>
<dds xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"
    xsi:noNamespaceSchemaLocation="http://community.rti.com/schema/6.1.1/dds_security_permissions.xsd">
    <permissions>
        <grant name="ForAnyDomainParticipant">
            <subject_name>emailAddress=dal@bst.com, CN=AnyDomainParticipant, O=bst, ST=Sichuan, C=CN</subject_name>
            <validity>
                <not_before>2020-06-01T13:00:00</not_before>
                <not_after>2120-06-01T13:00:00</not_after>
            </validity>
            <allow_rule>
                <domains>
{domains_content_per}
                </domains>
                <publish>
                    <topics>
{publish_topics_content}
                    </topics>
                </publish>
                <subscribe>
                    <topics>
{subscribe_topics_content}
                    </topics>
                </subscribe>
            </allow_rule>
            <default>DENY</default>
        </grant>
    </permissions>
    </dds>"""

    # Determine domains_content_gov based on domain_id
    if '-' in domain_id:
        min_id, max_id = domain_id.split('-')
        domains_content_gov = f"""                <id_range>
                    <min>{min_id}</min>
                    <max>{max_id}</max>
                </id_range>"""
        domains_content_per = f"""                    <id_range>
                        <min>{min_id}</min>
                        <max>{max_id}</max>
                    </id_range>"""
    else:
        domains_content_gov = f"""                <id_range>
                    <id>{domain_id}</id>
                </id_range>"""
        domains_content_per = f"""                    <id_range>
                        <id>{domain_id}</id>
                    </id_range>"""

    # Generate topic_rules_content for governance.xml
    topic_rules_content = '\n'.join(
        f"""                <topic_rule>
                    <topic_expression>{topic_name}</topic_expression>
                    <enable_discovery_protection>TRUE</enable_discovery_protection>
                    <enable_liveliness_protection>FALSE</enable_liveliness_protection>
                    <enable_read_access_control>TRUE</enable_read_access_control>
                    <enable_write_access_control>TRUE</enable_write_access_control>
                    <metadata_protection_kind>ENCRYPT</metadata_protection_kind>
                    <data_protection_kind>ENCRYPT</data_protection_kind>
                </topic_rule>""" for topic_name in topic_names
    )

    # Generate publish and subscribe topics content for permissions.xml
    publish_topics_content = '\n'.join(
        f"""                        <topic>{topic_name}</topic>""" for topic_name in topic_names
    )
    subscribe_topics_content = '\n'.join(
        f"""                        <topic>{topic_name}</topic>""" for topic_name in topic_names
    )

    # Generate governance.xml content
    governance_xml_content = governance_xml_template.format(
        domains_content_gov=domains_content_gov,
        topic_rules_content=topic_rules_content
    )

    # Generate permissions.xml content
    permissions_xml_content = permissions_xml_template.format(
        domains_content_per=domains_content_per,
        publish_topics_content=publish_topics_content,
        subscribe_topics_content=subscribe_topics_content
    )

    # Write governance.xml and permissions.xml to output_doc
    governance_file_path = os.path.join(output_doc, 'Governance.xml')
    permissions_file_path = os.path.join(output_doc, 'Permissions.xml')

    with open(governance_file_path, 'w') as f:
        f.write(governance_xml_content)

    with open(permissions_file_path, 'w') as f:
        f.write(permissions_xml_content)

    # print(f"Generated files:\n- {governance_file_path}\n- {permissions_file_path}")
    print("gen_xmls for rticonnextdds succeed.")

    return True