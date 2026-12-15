from sensores import Sensor


def linha_painel(sensor: Sensor) -> str:
    # So o contrato Sensor e consultado; o metodo chamado vem do objeto recebido.
    estado = "ALERTA" if sensor.em_alerta() else "OK"
    return f"{sensor.tag}: {sensor.valor():.1f} {sensor.unidade()} | {estado}"
