import sys
import os

# Define the function for generating governance.xml and permissions.xml
def fastdds_function(domain_id, topic_names, output_file):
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

    # Write governance.xml and permissions.xml to output_file
    governance_file_path = os.path.join(output_file, 'governance.xml')
    permissions_file_path = os.path.join(output_file, 'permissions.xml')

    with open(governance_file_path, 'w') as f:
        f.write(governance_xml_content)

    with open(permissions_file_path, 'w') as f:
        f.write(permissions_xml_content)

    print(f"Generated files:\n- {governance_file_path}\n- {permissions_file_path}")

    return True

def cyclonedds_function(domain_id, topic_names, output_file):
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

    # Write governance.xml and permissions.xml to output_file
    governance_file_path = os.path.join(output_file, 'governance.xml')
    permissions_file_path = os.path.join(output_file, 'permissions.xml')

    with open(governance_file_path, 'w') as f:
        f.write(governance_xml_content)

    with open(permissions_file_path, 'w') as f:
        f.write(permissions_xml_content)

    print(f"Generated files:\n- {governance_file_path}\n- {permissions_file_path}")

    return True


def rticonnextdds_function(domain_id, topic_names, output_file):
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

    # Write governance.xml and permissions.xml to output_file
    governance_file_path = os.path.join(output_file, 'governance.xml')
    permissions_file_path = os.path.join(output_file, 'permissions.xml')

    with open(governance_file_path, 'w') as f:
        f.write(governance_xml_content)

    with open(permissions_file_path, 'w') as f:
        f.write(permissions_xml_content)

    print(f"Generated files:\n- {governance_file_path}\n- {permissions_file_path}")

    return True


# Dictionary to store directory names and corresponding functions
dir_func_map = {
        'fastdds': fastdds_function,
        'cyclonedds': cyclonedds_function,
        'rticonnextdds': rticonnextdds_function
}

def check_domain_id(domain_id):
    """
    Check the validity of the domain_id.
    Currently, this function is a placeholder and always returns True.
    """
    return True

def check_topic_name(topic_name):
    """
    Check the validity of the topic_name.
    Currently, this function is a placeholder and always returns True.
    """
    return True

def parse_param(args):
    """
    Parses command-line arguments into domain_id and topic_names.
    Returns domain_id and a list of topic_names.
    """
    if len(args) < 2:
        print("Please provide at least two arguments: domain_id and at least one topic_name.")
        print("Usage: python main.py domain_id topic_name1 [topic_name2 ...]")
        sys.exit(1)

    domain_id = args[0]
    topic_names = args[1:]

    # Check domain_id and topic_names
    if not check_domain_id(domain_id):
        print(f"Error: Invalid domain_id: {domain_id}")
        sys.exit(1)
    for topic_name in topic_names:
        if not check_topic_name(topic_name):
            print(f"Error: Invalid topic_name: {topic_name}")
            sys.exit(1)

    return domain_id, topic_names

def get_output_dir():
    """
    Determines the output directory for storing files.
    Allows the user to choose the default or specify a custom path.
    """
    use_default = input("Use current directory for output? (Y/n): ").strip().lower()
    if use_default == 'n':
        custom_path = input("Please enter the desired directory path: ").strip()
        if not os.path.exists(custom_path):
            print(f"The directory {custom_path} does not exist. Exiting.")
            sys.exit(1)
        base_path = custom_path
    else:
        base_path = os.getcwd()

    return base_path

def get_unique_certs_dir(base_path):
    """
    Generates a unique directory name for certs by incrementing a number.
    """
    base_name = 'certs_'
    num = 1
    while True:
        certs_dir = os.path.join(base_path, f"{base_name}{num:06d}")
        if not os.path.exists(certs_dir):
            os.makedirs(certs_dir, exist_ok=True)
            return certs_dir
        num += 1

def main():
    # Get command line arguments, excluding the script name
    input_args = sys.argv[1:]
    
    # Parse the parameters
    domain_id, topic_names = parse_param(input_args)
    
    # Determine and create the base output directory
    base_dir = get_output_dir()
    
    # Generate a unique directory for certs
    certs_dir = get_unique_certs_dir(base_dir)
    print(f"Created base directory: {certs_dir}")
    
    global dir_func_map

    for dir_name, func in dir_func_map.items():
        # Create subdirectory path within the certs directory
        subdir_path = os.path.join(certs_dir, dir_name)
        os.makedirs(subdir_path, exist_ok=True)
        
        # Call the function with domain_id, topic_names, and subdirectory path
        func(domain_id, topic_names, subdir_path)

if __name__ == "__main__":
    main()
