<p align="center"><img src="screenshots/logo.png" alt="Rembg 2026 logo" width="96"></p>
<h1 align="center">Rembg 2026</h1>
<p align="center">Open-source AI background remover for Windows: cut subjects out of photos from the command line, a local browser UI, a Python library or an HTTP API</p>
<p align="center"><b>Rembg 2026 2.0.100 — free download for Windows 10 and Windows 11 (full version, offline installer, x64)</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-MIT-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-2.0.100-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cv/download_rembg-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

Rembg is an open-source background removal tool by Daniel Gatis, released under the MIT license. The repository at github.com/danielgatis/rembg was created on 10 August 2020, on 30 December 2026 it showed 26,498 stars and 2,637 forks, was last pushed the same day and is not archived. Release v2.0.100 was published on 30 December 2026 and ships three Windows installers: rembg-cli-cpu-installer.exe at 122 MB, rembg-cli-cpu-installer-arm64.exe at 108.7 MB and rembg-cli-gpu-installer.exe at 244.9 MB. On PyPI the same version requires Python 3.12 or newer, below 4.0. The release notes list a numba requirement that supports NumPy 2.5 and a report for an incomplete frame in the rembg b subcommand.

The core job is simple to state: give it a photo and it returns a PNG with the background made transparent. Everything else is about how you call it. The CLI has six subcommands, i for single files, p for folders with an optional watch mode, s for an HTTP server that also serves a Gradio page at localhost:7000, b for an RGB24 pixel stream from tools like FFmpeg, d to download models ahead of time and m to migrate models from the old ~/.u2net layout. The Python library exposes remove() and new_session() and accepts bytes, PIL images or NumPy arrays. Docker users can run danielgatis/rembg directly.

Under the hood it runs ONNX segmentation models. The default is bria-rmbg, BRIA AI's RMBG-2.0 at about 1.02 GB and 1024x1024 input, so it is the slowest local model but gives the best masks. Lighter picks include u2net, u2netp, silueta, isnet-general-use, isnet-anime, the BiRefNet family, SAM and BEN3. Edge handling has three levels: plain masks, cheap color decontamination with -dc, slow alpha matting with -a and network-based ViTMatte with -vm. Model weights carry their own licenses, separate from rembg's MIT: the default RMBG-2.0 asks for a paid BRIA agreement for commercial use. This page is an independent reference for the Windows edition; the button above leads to our own download page.

## Screenshots

![Rembg 2.0.100 Gradio web interface at localhost:7000 with the bria-rmbg model selected, a car photo in the Input panel and the background removed cutout in the Output panel](screenshots/rembg-2026-2.jpg)

![Rembg 2.0.100 Gradio web interface processing an anime illustration with bria-rmbg, alpha matting, threshold and erosion sliders visible and the cutout shown in the Output panel](screenshots/rembg-2026-1.jpg)

<p align="center">
  <a href="https://software-expert.cv/download_rembg-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features

- **Single file from the command line:** rembg i input.png output.png writes a transparent PNG. Omit the output path and it creates input.out.png beside the source; redirect stdout and the PNG goes to stdout instead, which is how curl piping works. Flags cover mask-only output with -om, alpha matting with -a, color decontamination with -dc and ViTMatte with -vm.
- **Batch folders and watch mode:** rembg p path/to/input path/to/output processes a whole folder. Adding -w turns it into a watcher that picks up new or changed files automatically, and the same edge flags apply to the batch.
- **Local web UI and HTTP API:** rembg s starts a server on port 7000. The browser page is a Gradio interface with an upload panel, a model picker, alpha matting, thresholds, erosion size, mask options, decontaminate, ViTMatte, raw arguments and a result panel. API documentation sits at http://localhost:7000/api, and curl can post a file or a URL to /api/remove. --no-ui turns the page off, --max-sessions limits cached models (default 8), --allow-remote-models enables the cloud backends.
- **Eighteen local models plus two cloud backends:** Local ONNX choices include bria-rmbg (default), u2net, u2netp, u2net_human_seg, u2net_cloth_seg, silueta, isnet-general-use, isnet-anime, sam, birefnet-general, birefnet-general-fp16, birefnet-general-lite, birefnet-portrait, birefnet-dis, birefnet-hrsod, birefnet-cod, birefnet-massive, ben3 and birefnet-dynamic. The withoutbg and atlascloud models call remote APIs and need an API key; images sent to them leave your machine.
- **Python library:** remove() accepts raw bytes, a PIL image or a NumPy array and returns the same shape back, with force_return_bytes=True to always get bytes. For batches, create one session with new_session() and pass session= to every call so the model loads once.
- **Edge modes for hair and fur:** The default naive cutout is right for products, cars and logos. -dc corrects color fringing on soft edges cheaply and is safe for whole batches. -a refines the mask shape with a closed-form solver and is much slower. -vm uses ViTMatte, which cannot fail to converge and recovers wispy strands; its default checkpoint is small-distinctions-646 at about 110 MB.
- **Video frames through a pipe:** rembg b width height reads RGB24 frames from stdin and writes numbered outputs, for example output-%03u.png. The documented FFmpeg line pipes rawvideo straight into it, so you can key a clip frame by frame.
- **Windows installers and pip extras:** Release v2.0.100 carries rembg-cli-cpu-installer.exe, rembg-cli-cpu-installer-arm64.exe and rembg-cli-gpu-installer.exe. The pip route uses rembg[cpu,cli], rembg[gpu,cli] or rembg[rocm,cli]; rembg[fp16] enables the float16 BiRefNet conversion on first use.
- **Model storage, migration and custom files:** Downloads land in ~/.rembg/models/<model>/ and the legacy ~/.u2net folder is still read. rembg m moves old models with a --dry-run preview, --delete-source and --clean-orphans options. Setting MODEL_CHECKSUM_DISABLED=1 lets a hand-converted ONNX file stay in place. REMBG_HOME relocates the whole store.
- **MIT code, licensed weights:** rembg itself is MIT, copyright Daniel Gatis. Model weights keep their own terms: RMBG-2.0 requires a paid BRIA agreement for commercial use, BEN3 carries the DINOv3 license with restrictions, and the cloud models are billed through withoutbg or Atlas Cloud accounts.

## What's new in 2.0.100

- **Single file from the command line**
- **Batch folders and watch mode**
- **Local web UI and HTTP API**
- **Eighteen local models plus two cloud backends**

## How to install

1. Install one route. On Windows download rembg-cli-cpu-installer.exe from release v2.0.100 on GitHub and run it; pick rembg-cli-gpu-installer.exe on an NVIDIA machine or the arm64 installer on Windows on ARM. The pip route is pip install "rembg[cpu,cli]" on Python 3.12 to 3.14.
2. Run a first cutout with rembg i photo.jpg photo_out.png. On the first call rembg downloads the default bria-rmbg model (about 1.02 GB) into ~/.rembg/models, so give it a minute and some disk.
3. For a smaller or faster model pass -m, for example rembg i -m u2net input.png output.png. Add -om to get only the mask, -dc to clean color fringing, -a for alpha matting or -vm for ViTMatte.
4. To process a folder run rembg p input_dir output_dir, and add -w to keep watching for new files. Prefer -dc over -a when results are not reviewed one by one.
5. For the browser interface run rembg s --host 0.0.0.0 --port 7000, then open http://localhost:7000. Pick a model, drop an image into Input, press Submit and check Output. Use Clear to reset and Flag to send feedback.
6. From scripts call the API with curl: curl -s -F file=@input.jpg "http://localhost:7000/api/remove" -o output.png, or pass url= to fetch a remote image. Add dc=true to decontaminate. Full API docs are at http://localhost:7000/api.
7. In Python import remove and new_session, create the session once and reuse it across a loop of files or images.
8. For Docker run docker run -v .:/data danielgatis/rembg i /data/input.png /data/output.png. For a GPU container build the Dockerfile_nvidia_cuda_cudnn_gpu image and pass --gpus all.
9. To pre-fetch models run rembg d. To move a legacy ~/.u2net collection into the current layout run rembg m --dry-run first, then rembg m.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, 64-bit. Release v2.0.100 also has an ARM64 CPU installer. macOS and Linux run through pip or Docker | Windows 11 x64 |
| Python | Python 3.12 or newer, below 4.0, for the pip route. The release installers bundle their own runtime | Python 3.12 or 3.13 |
| Processor and GPU | Any x64 CPU runs the CPU build. The GPU installer and rembg[gpu] need onnxruntime-gpu plus CUDA and cudnn-devel; AMD ROCm is Linux only and Apple uses CoreML | NVIDIA GPU with CUDA for faster inference |
| Memory | The default bria-rmbg model is about 1.02 GB on disk and runs at 1024x1024; lighter models such as silueta (43 MB) or u2netp are easier on RAM | 8 GB RAM or more with the default model |
| Disk Space | Models are stored under ~/.rembg/models/<model>/ and download on first use. The CPU installer is 122 MB, the ARM64 installer 108.7 MB, the GPU installer 244.9 MB; ViTMatte adds about 110 MB | 3 GB free for the default model plus a spare model |
| Internet | Needed to download a model the first time and for the withoutbg and atlascloud cloud models. After that local models work offline | Stable connection for the first run |
| Docker (optional) | danielgatis/rembg CPU image is about 1.6 GB; models are not included and download on first run. The CUDA image needs building and about 11 GB | Docker Desktop with volume mounts for data |
| Input image | Any format Pillow can open. The cloud models withoutbg and atlascloud accept uploads up to 20 MB and send the image to their servers | PNG or JPEG photos with a clear subject |

## Compatibility

- Windows 10 and Windows 11 x64, plus an ARM64 CPU installer in release v2.0.100
- macOS and Linux through pip with Python 3.12 or newer, below 4.0
- CPU backends: onnxruntime (rembg[cpu]). NVIDIA: onnxruntime-gpu, CUDA and cudnn-devel (rembg[gpu])
- AMD ROCm on Linux via onnxruntime-rocm (rembg[rocm]); Apple Silicon through the CoreML execution provider
- CLI subcommands: i single files, p folders with -w watch, s HTTP server and Gradio UI, b RGB24 stream, d model download, m legacy model migration
- Python library: remove(), new_session(), raw bytes, PIL images and NumPy arrays
- HTTP server on port 7000 with /api/remove endpoints and API docs at /api
- Docker: danielgatis/rembg CPU image about 1.6 GB; CUDA image built locally, about 11 GB, models not included
- Models: 18 local ONNX checkpoints under ~/.rembg/models plus the withoutbg and atlascloud cloud backends
- License: MIT for the code, Copyright (c) 2020 Daniel Gatis; model weights have separate licenses (bria-rmbg commercial use requires a BRIA agreement)
- Source: github.com/danielgatis/rembg, 26,498 stars, 2,637 forks, created 10 August 2020, last push 30 December 2026, not archived
- Release v2.0.100 published 30 December 2026; PyPI rembg 2.0.100 requires Python >=3.12,<4.0

## FAQ

<details>
<summary>Is Rembg free to use?</summary>

The tool itself is MIT licensed, copyright Daniel Gatis, and free to use, modify and redistribute. The models are separate: the default bria-rmbg is BRIA AI's RMBG-2.0 and its license requires a paid agreement for commercial use, BEN3 carries the DINOv3 license with restrictions, and the withoutbg and atlascloud models are paid cloud APIs. Check the model you pick before commercial work.

</details>

<details>
<summary>Which Windows download do I need?</summary>

Release v2.0.100 has three installers: rembg-cli-cpu-installer.exe at 122 MB for standard x64 Windows, rembg-cli-cpu-installer-arm64.exe at 108.7 MB for Windows on ARM, and rembg-cli-gpu-installer.exe at 244.9 MB for NVIDIA machines. The GPU build still expects a working CUDA and cudnn-devel setup; if that is a problem, use the CPU installer with rembg[cpu].

</details>

<details>
<summary>Which Python version does the pip install need?</summary>

Python 3.12 or newer, below 4.0, for rembg 2.0.100. Support for newer Python releases follows onnxruntime, since that is the runtime doing inference.

</details>

<details>
<summary>Why is the first run slow?</summary>

The default bria-rmbg model is about 1.02 GB and downloads on first use into ~/.rembg/models/bria-rmbg. It also runs at 1024x1024, so it is the heaviest local model. Use rembg d to download ahead of time, or pass -m u2net or -m silueta for a faster model with blockier edges.

</details>

<details>
<summary>How do I choose between -dc, -a and -vm?</summary>

Use the default for hard-edged subjects such as products, cars and logos. Use -dc when the cutout has a colored halo from the background; it is cheap and cannot fail. Use -a when the mask shape itself is wrong, for example hair cut through, accepting the slower closed-form solver. Use -vm when you need wispy hair or fur back; ViTMatte downloads a checkpoint of about 110 MB on first use and is slower than -a.

</details>

<details>
<summary>Can it run on a GPU?</summary>

Yes, through rembg[gpu] with onnxruntime-gpu, CUDA and cudnn-devel, which can be fiddly; the README points to issue 668 for the steps. If the GPU setup fails, rembg[cpu] with onnxruntime still works. AMD GPUs use onnxruntime-rocm on Linux, and Apple Silicon can enable CoreML through providers.

</details>

<details>
<summary>How do I remove backgrounds from a whole folder?</summary>

Run rembg p input_folder output_folder. Add -w to watch the folder and process new or changed files as they appear. Edge flags such as -dc apply to the whole batch, and running one session in Python gives more control when you need per-file settings.

</details>

<details>
<summary>How do I open the browser interface?</summary>

Run rembg s --host 0.0.0.0 --port 7000 and open http://localhost:7000. The page shows the model picker, alpha matting, foreground and background thresholds, erosion size, mask options, decontaminate and ViTMatte toggles, raw arguments and the output panel. Pass --no-ui if you only need the HTTP API and want to save idle CPU.

</details>

<details>
<summary>Is there an HTTP API?</summary>

Yes. With the server running, POST a file to http://localhost:7000/api/remove or pass a url= parameter, and add dc=true for color decontamination. The full reference is served at http://localhost:7000/api. Cloud models are off by default so a keyless request is never billed to the server's environment; enable them with --allow-remote-models.

</details>

<details>
<summary>Where are models stored and can I move my old ones?</summary>

New downloads go to ~/.rembg/models/<model>/ and the legacy ~/.u2net directory is still read, so upgrading does not re-download anything. Run rembg m --dry-run to preview the move, then rembg m to copy them across; add --delete-source to remove the originals and --clean-orphans to clear leftover tmp files. REMBG_HOME changes the base directory.

</details>

<details>
<summary>Does it work offline?</summary>

Local models run offline once downloaded; setup and the first model download need internet. The withoutbg and atlascloud models send the image to remote servers, need an API key and accept up to 20 MB per upload.

</details>

<details>
<summary>Where do the two screenshots on this page come from?</summary>

Both were taken locally from the official Gradio interface served by rembg 2.0.100 with rembg s on port 7000. The first shows the default bria-rmbg model cutting out examples/car-1.jpg from the project repository; the second shows examples/anime-girl-1.jpg processed in the same interface. The sidebar labels, model name and sliders are the real defaults of the 2.0.100 web UI.

</details>

<details>
<summary>Where can I download Rembg 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the Rembg 2026 2.0.100 offline installer guide for Windows 10 and Windows 11 (x64) with system requirements, screenshots and FAQ. Keywords: rembg 2026 free download, rembg 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cv/download_rembg-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the MIT License. Copyright (c) 2026 Daniel Gatis.
