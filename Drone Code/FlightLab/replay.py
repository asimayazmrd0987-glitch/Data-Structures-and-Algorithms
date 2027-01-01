"""Generate an offline browser replay with four precomputed simulation runs."""
import json
from pathlib import Path
import drone
import fixed_wing

ROOT = Path(__file__).resolve().parent


def pack(rows, fields):
    return [{k:round(r[k],5) if isinstance(r[k],float) else r[k] for k in fields.split()}
            for r in list(rows)[::2]]


def build():
    base = "time_s phase x_m y_m z_m target_z_m "
    wing = base+"speed_m_s heading_deg bank_deg lift_N thrust_N"
    quad = base+"yaw_deg roll_deg pitch_deg gust_y_N motor_FL_N motor_FR_N motor_RR_N motor_RL_N"
    data = [pack(fixed_wing.simulate(c),wing) for c in (True,False)]
    data += [pack(drone.simulate(gust=g),quad) for g in (1.8,0.)]
    page = (ROOT/"template.html").read_text(encoding="utf8")
    html = page.replace("/*TRACE*/null",json.dumps(data,separators=(',',':')))
    (ROOT/"replay.html").write_text(html,encoding="utf8")


if __name__ == "__main__":
    build()
