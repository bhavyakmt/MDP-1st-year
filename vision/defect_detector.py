"""Placeholder for MORPH-X inspection detection.

No defect class or example images have been selected yet. This intentionally
does not label cracks, corrosion, or other conditions as detected.
"""
import argparse


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", help="reserved for the selected camera stream")
    parser.parse_args()
    raise SystemExit(
        "Defect detection is not configured yet. Choose a defect type and collect "
        "representative camera images first. Use camera_viewer.py for live video."
    )


if __name__ == "__main__":
    main()
