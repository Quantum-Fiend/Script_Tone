import os
import shutil
import zipfile
import subprocess

def build_project():
    print("Building Project...")
    # Assuming build.cmd exists and cmake is ready
    if os.path.exists("build.cmd"):
        subprocess.check_call(["build.cmd"])
    else:
        print("Warning: build.cmd not found, assuming built.")

def create_dist():
    if os.path.exists("dist"):
        shutil.rmtree("dist")
    os.makedirs("dist")
    
    zip_name = "dist/SonicForge_v1.0.0.zip"
    print(f"Creating {zip_name}...")
    
    with zipfile.ZipFile(zip_name, 'w', zipfile.ZIP_DEFLATED) as zf:
        # Include Headers
        for root, dirs, files in os.walk("src/include"):
            for file in files:
                zf.write(os.path.join(root, file), os.path.join("include", file))
        
        # Include Binaries (Windows)
        bin_dir = "build/bin/Release"
        if os.path.exists(bin_dir):
            for file in os.listdir(bin_dir):
                if file.endswith(".dll") or file.endswith(".exe"):
                    zf.write(os.path.join(bin_dir, file), os.path.join("bin", file))
        
        # Include Bindings
        zf.write("bindings/python/polydsp.py", "python/polydsp.py")
        
        # Include Docs
        zf.write("README.md", "README.md")
        if os.path.exists("docs/API_REFERENCE.md"):
            zf.write("docs/API_REFERENCE.md", "docs/API_REFERENCE.md")
            
    print("Release Package Created Successfully.")

if __name__ == "__main__":
    # build_project() # Skip for now to avoid hanging if build env is missing
    create_dist()
