import os
import subprocess

from SCons.Script import Import

Import("env")


def _generate_ipa_config():
    project_dir = env.subst("$PROJECT_DIR")
    build_dir = env.subst("$BUILD_DIR")
    python_exe = env.subst("$PYTHONEXE")

    script_path = os.path.join(
        project_dir,
        "managed_components",
        "espressif__esp_ipa",
        "tools",
        "config",
        "esp_ipa_config.py",
    )
    output_path = os.path.join(
        build_dir,
        "esp-idf",
        "espressif__esp_ipa",
        "esp_video_ipa_config.c",
    )

    if not os.path.exists(script_path):
        print(f"[gen_ipa_config] skip: {script_path} not found")
        return

    os.makedirs(os.path.dirname(output_path), exist_ok=True)
    subprocess.check_call([python_exe, script_path, "-o", output_path, "-v", "1"])
    print(f"[gen_ipa_config] wrote {output_path}")


_generate_ipa_config()
