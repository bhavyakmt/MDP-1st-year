"""View or record a USB camera or phone-provided network stream."""
import argparse
from datetime import datetime
from pathlib import Path
import cv2


def parse_source(value):
    try:
        return int(value)
    except ValueError:
        return value


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", default="0",
                        help="camera index (0) or phone stream URL")
    args = parser.parse_args()
    source = parse_source(args.source)
    capture = cv2.VideoCapture(source)
    if not capture.isOpened():
        raise SystemExit("Could not open camera. Check the camera index or phone stream URL.")

    recording = False
    writer = None
    output_path = None
    print("Camera ready. Q/Esc quits, S saves a still, R starts/stops recording.")
    print("For a phone camera, pass the stream URL: python camera_viewer.py --source <URL>")
    try:
        while True:
            ok, frame = capture.read()
            if not ok:
                print("No frame received; camera stream may have disconnected.")
                break
            preview = frame.copy()
            label = "REC" if recording else "LIVE"
            cv2.putText(preview, label, (16, 32), cv2.FONT_HERSHEY_SIMPLEX,
                        0.8, (0, 0, 0), 3, cv2.LINE_AA)
            cv2.putText(preview, label, (16, 32), cv2.FONT_HERSHEY_SIMPLEX,
                        0.8, (255, 255, 255), 1, cv2.LINE_AA)
            cv2.imshow("MORPH-X camera", preview)
            if recording and writer is not None:
                writer.write(frame)

            key = cv2.waitKey(1) & 0xFF
            if key in (27, ord('q')):
                break
            if key == ord('s'):
                name = "MORPHX_frame_" + datetime.now().strftime("%Y%m%d_%H%M%S") + ".jpg"
                cv2.imwrite(str(Path.cwd() / name), frame)
                print("Saved", name)
            if key == ord('r'):
                if recording:
                    recording = False
                    writer.release()
                    writer = None
                    print("Saved", output_path)
                else:
                    height, width = frame.shape[:2]
                    output_path = Path.cwd() / ("MORPHX_video_" + datetime.now().strftime("%Y%m%d_%H%M%S") + ".mp4")
                    writer = cv2.VideoWriter(str(output_path), cv2.VideoWriter_fourcc(*"mp4v"),
                                             20.0, (width, height))
                    if not writer.isOpened():
                        writer.release()
                        writer = None
                        print("Could not start recording.")
                    else:
                        recording = True
                        print("Recording to", output_path)
    finally:
        if writer is not None:
            writer.release()
        capture.release()
        cv2.destroyAllWindows()


if __name__ == "__main__":
    main()
