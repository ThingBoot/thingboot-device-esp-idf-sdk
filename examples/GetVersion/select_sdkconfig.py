Import("env")

defaults = ["sdkconfig.defaults"]
if env["PIOENV"] != "esp32":
    defaults.append("sdkconfig.mesh.defaults")
if env["PIOENV"] == "esp32s3":
    defaults.append("sdkconfig.mesh_gateway.defaults")
if env["PIOENV"] == "esp32c2":
    defaults.append("../../config/scenes/ble_mesh_c2.conf")
env["ENV"]["SDKCONFIG_DEFAULTS"] = ";".join(defaults)
