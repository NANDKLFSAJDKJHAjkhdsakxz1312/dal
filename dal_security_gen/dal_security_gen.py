import os
import argparse
import subprocess
from gen_xmls import gen_fastdds_gov_and_perms
from gen_xmls import gen_cyclonedds_gov_and_perms
from gen_xmls import gen_rticonnextdds_gov_and_perms

# Define supported DDS types and their functions for different tasks
DDS_FUNCTIONS = {
    "fastdds": {
        "gen_root_ca": [
            "openssl req -nodes -x509 -days 36500 -sha256 -newkey ec -pkeyopt ec_paramgen_curve:prime256v1 -config {id_ca_cnf} -keyout {id_key} -out {id_cert}",
            "openssl req -nodes -x509 -days 36500 -sha256 -newkey ec -pkeyopt ec_paramgen_curve:prime256v1 -config {perm_ca_cnf} -keyout {perm_key} -out {perm_cert}",
        ],
        "gen_part_ca": [
            "touch IdentityCaIndex",
            "openssl req -nodes -new -newkey ec -pkeyopt ec_paramgen_curve:prime256v1 -config {part_cnf} -keyout {part_key} -out {part_req}",
            "openssl ca -batch -create_serial -days 36500 -config {id_cnf} -cert {id_cert} -keyfile {id_key} -in {part_req} -out {part_cert}",
            "rm -rf *IdentityCaIndex*",
            "rm -rf *IdentityCaSerial*",
            "ls | grep -E '^[A-F0-9]{{40}}\\.pem$' | xargs rm -f",
        ],
        "gen_xmls": gen_fastdds_gov_and_perms,  # Handled by custom functions
        "sign_xmls": [
            "openssl smime -sign -in {gov_xml} -text -out {gov_signed} -signer {perm_cert} -inkey {perm_key}",
            "openssl smime -sign -in {perm_xml} -text -out {perm_signed} -signer {perm_cert} -inkey {perm_key}"
        ]
    },
    "cyclonedds": {
        "gen_root_ca": [
            "openssl req -nodes -new -x509 -days 36500 -newkey rsa:2048 -config {id_ca_cnf} -keyout {id_key} -out {id_cert}",
            "openssl req -nodes -new -x509 -days 36500 -newkey rsa:2048 -config {perm_ca_cnf} -keyout {perm_key} -out {perm_cert}",
        ],
        "gen_part_ca": [
            "openssl req -nodes -new -newkey rsa:2048 -config {part_cnf} -keyout {part_key} -out {part_req}",
            "openssl x509 -req -days 36500 -CAcreateserial -in {part_req} -CA {id_cert} -CAkey {id_key} -out {part_cert}",
        ],
        "gen_xmls": gen_cyclonedds_gov_and_perms,  # Handled by custom functions
        "sign_xmls": [
            "openssl smime -sign -in {gov_xml} -text -out {gov_signed} -signer {perm_cert} -inkey {perm_key}",
            "openssl smime -sign -in {perm_xml} -text -out {perm_signed} -signer {perm_cert} -inkey {perm_key}"
        ]
    },
    "rticonnextdds": {
        "gen_root_ca": [
            "openssl req -nodes -x509 -days 36500 -sha256 -newkey ec -pkeyopt ec_paramgen_curve:prime256v1 -config {id_ca_cnf} -keyout {id_key} -out {id_cert}",
            "openssl req -nodes -x509 -days 36500 -sha256 -newkey ec -pkeyopt ec_paramgen_curve:prime256v1 -config {perm_ca_cnf} -keyout {perm_key} -out {perm_cert}",
        ],
        "gen_part_ca": [
            "mkdir tmp_files",
            "openssl req -nodes -new -newkey ec -pkeyopt ec_paramgen_curve:prime256v1 -config {part_cnf} -keyout {part_key} -out tmp_files/Part.csr",
            "openssl x509 -req -days 36500 -text -CAcreateserial -in tmp_files/Part.csr -CA {id_cert} -CAkey {id_key} -out {part_cert}",
            "rm -rf tmp_files"
        ],
        "gen_xmls": gen_rticonnextdds_gov_and_perms,  # Handled by custom functions
        "sign_xmls": [
            "openssl smime -sign -in {gov_xml} -text -out {gov_signed} -signer {perm_cert} -inkey {perm_key}",
            "openssl smime -sign -in {perm_xml} -text -out {perm_signed} -signer {perm_cert} -inkey {perm_key}"
        ]
    }
}

def run_openssl_command(command):
    """
    Run an OpenSSL or other security-related command using subprocess.
    """
    try:
        result = subprocess.run(command, check=True, shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        # For Debug
        # print(f"Command succeeded: {command}")
        if result.returncode != 0:
            print(f"Command failed with return code {result.returncode}")
            print(f"Error output: {result.stderr.decode()}")
            print(f"Standard output: {result.stdout.decode()}")
            exit(1)
    except subprocess.CalledProcessError as e:
        print(f"Command failed: {command}")
        print(f"Error occurred: {e}")
        print(f"Error output: {e.stderr.decode() if e.stderr else 'No stderr output'}")
        print("Dal security generation failed, please check if the parameters are correct...")
        exit(1)


def execute_dds_commands(dds_type, function, output_dir, **kwargs):
    """
    Execute commands for a specific DDS type and function using the provided configuration.
    """
    if dds_type not in DDS_FUNCTIONS:
        print(f"Unsupported DDS type: {dds_type}")
        return

    if function not in DDS_FUNCTIONS[dds_type] and function != "gen_xmls":
        print(f"Unsupported function: {function} for DDS type: {dds_type}")
        return

    dds_output_dir = os.path.join(output_dir, dds_type)
    os.makedirs(dds_output_dir, exist_ok=True)

    if function == "gen_xmls":
        DDS_FUNCTIONS[dds_type]["gen_xmls"](kwargs['domain_id'], kwargs['topics'], dds_output_dir)
    else:
        for command_template in DDS_FUNCTIONS[dds_type][function]:
            command = command_template.format(**kwargs)
            # For Debug
            # print(f"Executing command for {dds_type}: {command}")
            run_openssl_command(command)
        print(f"{function} for {dds_type} succeed.")

def parse_arguments():
    """
    Parse command-line arguments to determine the action to perform.
    """
    parser = argparse.ArgumentParser(description="DAL Security Generation Script")
    subparsers = parser.add_subparsers(dest="command", help="Sub-command help")

    # Sub-parser for gen_root_ca
    parser_root_ca = subparsers.add_parser("gen_root_ca", help="Generate root CA certificates, including Identity CA and Permissions CA")
    parser_root_ca.add_argument("--id_ca_cnf", required=True, help="Path to IdentityCa.cnf file")
    parser_root_ca.add_argument("--perm_ca_cnf", required=True, help="Path to PermissionsCa.cnf file")
    parser_root_ca.add_argument("--output", required=True, help="Output directory for root CA documents")

    # Sub-parser for gen_part_ca
    parser_part_ca = subparsers.add_parser("gen_part_ca", help="Generate participant CA certificates")
    parser_part_ca.add_argument("--part_cnf", required=True, help="Path to Part.cnf file")
    parser_part_ca.add_argument("--id_ca_cert_path", required=True, help="Path to directory containing Identity CA certificates")
    parser_part_ca.add_argument("--id_ca_conf_path", required=True, help="Path to directory containing Identity CA config file")
    parser_part_ca.add_argument("--output", required=True, help="Output directory for participant CA documents")

    # Sub-parser for gen_xmls
    parser_gen_xmls = subparsers.add_parser("gen_xmls", help="Generate governance.xml and permissions.xml files")
    parser_gen_xmls.add_argument("--domain_id", required=True, help="Domain ID for the XML configuration")
    parser_gen_xmls.add_argument("--topics", nargs='+', required=True, help="List of topics for the XML configuration")
    parser_gen_xmls.add_argument("--output", required=True, help="Output directory for XML documents")

    # Sub-parser for sign_xmls
    parser_sign_xmls = subparsers.add_parser("sign_xmls", help="Sign governance.xml and permissions.xml files")
    parser_sign_xmls.add_argument("--perm_ca_cert_dir", required=True, help="Path to directory containing CA certificates")
    parser_sign_xmls.add_argument("--xmls_path", required=True, help="Directory to governance and permissions xml files")
    parser_sign_xmls.add_argument("--output", required=True, help="Output directory for signed XML documents")

    # Sub-parser for gen_all
    parser_gen_all = subparsers.add_parser("gen_all", help="Generate all required certificates and signed XML files")
    parser_gen_all.add_argument("--domain_id", required=True, help="Domain ID for the XML configuration")
    parser_gen_all.add_argument("--topics", nargs='+', required=True, help="List of topics for the XML configuration")
    parser_gen_all.add_argument("--output", required=True, help="Output directory for all generated documents")

    return parser.parse_args()

def main():
    args = parse_arguments()

    if args.command == "gen_root_ca":
        for dds_type in DDS_FUNCTIONS.keys():
            execute_dds_commands(
                dds_type,
                args.command,
                args.output,
                id_ca_cnf=args.id_ca_cnf,
                perm_ca_cnf=args.perm_ca_cnf,
                id_cert=os.path.join(args.output, dds_type, "IdentityCaCert.pem"),
                id_key=os.path.join(args.output, dds_type, "IdentityCaKey.pem"),
                perm_cert=os.path.join(args.output, dds_type, "PermissionsCaCert.pem"),
                perm_key=os.path.join(args.output, dds_type, "PermissionsCaKey.pem")
            )
    elif args.command == "gen_part_ca":
        for dds_type in DDS_FUNCTIONS.keys():
            execute_dds_commands(
                dds_type,
                args.command,
                args.output,
                part_cnf=args.part_cnf,
                id_cert=os.path.join(args.id_ca_cert_path, dds_type, "IdentityCaCert.pem"),
                id_key=os.path.join(args.id_ca_cert_path, dds_type, "IdentityCaKey.pem"),
                id_cnf=os.path.join(args.id_ca_conf_path, dds_type, "IdentityCa.Cnf"),
                part_cert=os.path.join(args.output, dds_type, "PartCert.pem"),
                part_key=os.path.join(args.output, dds_type, "PartKey.pem"),
                part_req=os.path.join(args.output, dds_type, "PartReq.pem"),
            )
    elif args.command == "gen_xmls":
        topics = args.topics  # List of topics
        for dds_type in DDS_FUNCTIONS.keys():
            execute_dds_commands(
                dds_type,
                args.command,
                args.output,
                domain_id=args.domain_id,
                topics=topics
            )
    elif args.command == "sign_xmls":
        for dds_type in DDS_FUNCTIONS.keys():
            execute_dds_commands(
                dds_type,
                args.command,
                args.output,
                gov_xml=os.path.join(args.xmls_path, dds_type, "Governance.xml"),
                perm_xml=os.path.join(args.xmls_path, dds_type, "Permissions.xml"),
                gov_signed=os.path.join(args.output, dds_type, "Governance.p7s"),
                perm_signed=os.path.join(args.output, dds_type, "Permissions.p7s"),
                perm_cert=os.path.join(args.perm_ca_cert_dir, dds_type, "PermissionsCaCert.pem"),
                perm_key=os.path.join(args.perm_ca_cert_dir, dds_type, "PermissionsCaKey.pem"),
            )
    elif args.command == "gen_all":
        # Paths for default configuration files
        id_ca_cnf = "./resource/IdentityCa.cnf"
        perm_ca_cnf = "./resource/PermissionsCa.cnf"
        part_cnf = "./resource/Part.cnf"

        # Step 1: Generate root CA certificates
        for dds_type in DDS_FUNCTIONS.keys():
            execute_dds_commands(
                dds_type,
                "gen_root_ca",
                args.output,
                id_ca_cnf=id_ca_cnf,
                perm_ca_cnf=perm_ca_cnf,
                id_cert=os.path.join(args.output, dds_type, "IdentityCaCert.pem"),
                id_key=os.path.join(args.output, dds_type, "IdentityCaKey.pem"),
                perm_cert=os.path.join(args.output, dds_type, "PermissionsCaCert.pem"),
                perm_key=os.path.join(args.output, dds_type, "PermissionsCaKey.pem")
            )
        
        # Step 2: Generate participant CA certificates
        for dds_type in DDS_FUNCTIONS.keys():
            execute_dds_commands(
                dds_type,
                "gen_part_ca",
                args.output,
                part_cnf=part_cnf,
                id_cert=os.path.join(args.output, dds_type, "IdentityCaCert.pem"),
                id_key=os.path.join(args.output, dds_type, "IdentityCaKey.pem"),
                id_cnf=id_ca_cnf,
                part_cert=os.path.join(args.output, dds_type, "PartCert.pem"),
                part_key=os.path.join(args.output, dds_type, "PartKey.pem"),
                part_req=os.path.join(args.output, dds_type, "PartReq.pem")
            )

        # Step 3: Generate XML files
        topics = args.topics  # List of topics
        for dds_type in DDS_FUNCTIONS.keys():
            execute_dds_commands(
                dds_type,
                "gen_xmls",
                args.output,
                domain_id=args.domain_id,
                topics=topics
            )
        
        # Step 4: Sign XML files
        for dds_type in DDS_FUNCTIONS.keys():
            execute_dds_commands(
                dds_type,
                "sign_xmls",
                args.output,
                gov_xml=os.path.join(args.output, dds_type, "Governance.xml"),
                perm_xml=os.path.join(args.output, dds_type, "Permissions.xml"),
                gov_signed=os.path.join(args.output, dds_type, "Governance.p7s"),
                perm_signed=os.path.join(args.output, dds_type, "Permissions.p7s"),
                perm_cert=os.path.join(args.output, dds_type, "PermissionsCaCert.pem"),
                perm_key=os.path.join(args.output, dds_type, "PermissionsCaKey.pem"),
            )

if __name__ == "__main__":
    main()
