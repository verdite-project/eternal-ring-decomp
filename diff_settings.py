def apply(config, args):
    config["arch"] = "mipsee"
    config["baseimg"] = "baserom/us/SLUS_200.15"
    config["myimg"] = "build/er.elf"
    config["mapfile"] = "build/er.map"
    config["source_directories"] = ["src", "include"]
    config["make_command"] = ["./build.sh"]
    config["objdump_executable"] = "mips-linux-gnu-objdump"
    config["show_line_numbers_default"] = True
