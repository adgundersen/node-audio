{
  "targets": [
    {
      "target_name": "nodeaudio",
      "sources": [ "src/nodeaudio.c", "src/audio_handler.c", "src/frame_buffer.c" ],
      "include_dirs": [
        "/usr/local/include"
      ],
      "link_settings": {
        "libraries": [
          "-lportaudio"
        ]
      }
    }
  ]
}
