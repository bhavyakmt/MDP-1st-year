"""Build the MORPH-X wide/stable configuration in Autodesk Fusion."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import MORPHX_Fusion_Builder
MORPHX_Fusion_Builder.run_mode('WIDE')
