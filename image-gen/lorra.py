import torch
import safetensors.torch
from diffusers import StableDiffusionXLPipeline
from diffusers.schedulers import EulerAncestralDiscreteScheduler

# ============================================================================
# STEP 1: Detect LoRA rank from the safetensors file
# ============================================================================

lora_path = "Someth.safetensors"

weights = safetensors.torch.load_file(lora_path)

# Find a lora_down weight to infer rank
sample_key = None
for key in weights.keys():
    if 'lora_down.weight' in key:
        sample_key = key
        break

if sample_key:
    sample_weight = weights[sample_key]
    rank = sample_weight.shape[0]
    print(f"Detected rank from '{sample_key}': {rank}")
    print(f"Weight shape: {sample_weight.shape}")
else:
    print("ERROR: No lora_down.weight found in file")
    rank = None

# ============================================================================
# STEP 2: Load SDXL base model and scheduler
# ============================================================================

print("\nLoading base model...")

base_model_id = "Laxhar/noobai-XL-1.1"  # CPU-friendly option (~4 GB)
# Alternative: "segmind/SSD-1B" (~1 GB, even smaller)

pipe = StableDiffusionXLPipeline.from_pretrained(
    base_model_id,
    torch_dtype=torch.float32,  # CPU uses float32
    use_safetensors=True,
    low_cpu_mem_usage=False
)

# Set scheduler for SDXL
pipe.scheduler = EulerAncestralDiscreteScheduler.from_config(
    pipe.scheduler.config
)

# Move to CPU (explicit, though default on CPU-only systems)
pipe = pipe.to("cpu")

print("Base model loaded successfully.")

# ============================================================================
# STEP 3: Load LoRA weights with detected rank
# ============================================================================

print(f"\nLoading LoRA with rank={rank}...")

if rank:
    try:
        pipe.load_lora_weights(
            lora_path,
            weight_name=None,  # Direct file path
            r=rank,            # Explicit rank
            adapter_name="default"
        )
        print("LoRA loaded successfully!")
    except Exception as e:
        print(f"Error loading LoRA: {e}")
        print("Attempting alternative load method...")
        try:
            pipe.load_lora_weights(lora_path)
            print("LoRA loaded with default settings.")
        except Exception as e2:
            print(f"Alternative load also failed: {e2}")

# ============================================================================
# STEP 4: Test generation with LoRA
# ============================================================================

print("\nGenerating image with LoRA...")

prompt = "SomethStuff"
negative_prompt = ""

try:
    # SDXL turbo settings: fewer steps, lower CFG
    image = pipe(
        prompt=prompt,
        negative_prompt=negative_prompt,
        height=512,
        width=512,
        num_inference_steps=1,
        guidance_scale=6.5,
        lora_scale=0.65  # Typical for style LoRAs
    ).images[0]
    
    image.save("output.png")
    print("Image saved to output.png")
    
except Exception as e:
    print(f"Generation failed: {e}")
    import traceback
    traceback.print_exc()

