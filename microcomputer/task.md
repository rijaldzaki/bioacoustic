- Merekam (arecord)
- Menyimpan
- Mengirim

  - Pengiriman berhasil file dihapus.
  - Kirim ulang file-file yang sebelumnya.

- Kirim mqtt untuk sleep berdasarkan

# Turn off after upload data

mosquitto_pub -h mqtt.covwatch.net -p 1889 -t biokustik/pc/BIO-0003/cmd/value -m POWER_OFF=300
