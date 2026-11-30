"""Compile the pinned firmware's button and chat paths against host adapters."""
from pathlib import Path
import re
import sys

source, output = map(Path, sys.argv[1:])
board = (source / "main/boards/respeaker-xvf3800/respeaker_xvf3800_board.cc").read_text()
application = (source / "main/application.cc").read_text()


def extract_function(text, signature, indent=""):
    pattern = rf"^{indent}{re.escape(signature)} \{{\n.*?^{indent}\}}"
    match = re.search(pattern, text, re.MULTILINE | re.DOTALL)
    if not match:
        raise ValueError(f"Upstream function not found: {signature}")
    return match.group() + "\n"


(output / "button.inc").write_text(extract_function(board, "void InitializeButtons()", "    "))
(output / "chat.inc").write_text("".join(
    extract_function(application, signature) for signature in [
        "void Application::HandleToggleChatEvent()",
        "void Application::ContinueOpenAudioChannel(ListeningMode mode)",
        "void Application::SetListeningMode(ListeningMode mode)",
    ]
))
