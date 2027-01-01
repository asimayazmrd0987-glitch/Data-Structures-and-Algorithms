"""Checks for the two educational models. Run python3 -m unittest -v."""
import math
import unittest
import drone as d
import fixed_wing as w


class Physics(unittest.TestCase):
    def test_balanced_hover(self):
        hover = (d.MASS*d.G/4,)*4
        p = d.Plant(pos=(0,0,2),forces=hover)
        for _ in range(250):
            p.step(hover,d.ZERO)
        self.assertEqual(p.pos,(0.,0.,2.))
        self.assertEqual(p.angles,d.ZERO)

    def test_mixer_round_trip(self):
        for torque in [(0.1,-0.12,0.02),(-0.2,0.1,-0.03),d.ZERO]:
            total,actual = d.wrench(d.mix(12,torque))
            self.assertAlmostEqual(total,12)
            for x,y in zip(torque,actual):
                self.assertAlmostEqual(x,y)

    def test_mixer_limits(self):
        for force in [-2,0,2,12,25,26,38]:
            motors = d.mix(force,(42,-10,20))
            self.assertTrue(all(0 <= f <= d.MAX_FORCE for f in motors))
            self.assertAlmostEqual(sum(motors),min(max(force,0.),4*d.MAX_FORCE))

    def test_wrapped_heading(self):
        self.assertAlmostEqual(d.wrap(math.radians(358)),math.radians(-2))

    def test_lift_square_law(self):
        self.assertAlmostEqual(w.pressure_area(12)/w.pressure_area(6),4.)


class Wing(unittest.TestCase):
    def test_cruise_balance(self):
        plane = w.Plane()
        for _ in range(100):
            plane.step(*w.control(plane,w.START_HEIGHT,0))
        self.assertAlmostEqual(plane.height,w.START_HEIGHT)
        self.assertAlmostEqual(plane.speed,w.CRUISE)
        self.assertAlmostEqual(plane.x,2*w.CRUISE)

    def test_turn_and_recovery(self):
        a = list(w.simulate())
        self.assertEqual(len(a),1801)
        self.assertAlmostEqual(a[-1]['z_m'],30,places=2)
        self.assertTrue(100 < a[-1]['heading_deg'] < 104)
        self.assertLess(max(abs(r['speed_m_s']-14) for r in a),0.25)
        self.assertAlmostEqual(a[800]['bank_deg'],20,places=2)
        self.assertAlmostEqual(a[800]['lift_N']*math.cos(math.radians(20)),w.MASS*w.G,delta=0.03)

    def test_bank_compensation(self):
        def loss(enabled):
            return 36-min(r['z_m'] for r in w.simulate(enabled) if 12<=r['time_s']<23)
        self.assertLess(loss(True),0.05)
        self.assertGreater(loss(False),0.4)


class Quad(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rows = list(d.simulate())

    def test_route(self):
        self.assertEqual(len(self.rows),1501)
        self.assertAlmostEqual(self.rows[300]['z_m'],2,delta=.02)
        self.assertAlmostEqual(self.rows[850]['x_m'],3,delta=.03)
        self.assertAlmostEqual(self.rows[1100]['yaw_deg'],90,delta=.5)
        self.assertLess(max(r['z_m'] for r in self.rows),2.1)

    def test_gust(self):
        peak = max(abs(r['y_m']) for r in self.rows)
        self.assertTrue(0.2 < peak < 0.25)
        self.assertLess(max(abs(r['y_m']) for r in self.rows[400:]),0.02)

    def test_reproducible(self):
        self.assertEqual(self.rows,list(d.simulate()))

    def test_landing_and_limits(self):
        for seed,gust in [(7,1.8),(7,0),(0,-3),(8,3),(101,0)]:
            with self.subTest(seed=seed,gust=gust):
                rows = list(d.simulate(seed,gust))
                end = rows[-1]
                self.assertEqual(end['phase'],'Disarmed')
                self.assertLess(math.hypot(end['x_m'],end['y_m']),.02)
                self.assertTrue(0 < end['touchdown_m_s'] < .15)
                self.assertTrue(all(0 <= v <= d.MAX_FORCE for r in rows
                                    for k,v in r.items() if k.startswith(('motor_','command_'))))
                self.assertTrue(all(r['z_m']>=0 for r in rows))
                self.assertTrue(all(v==0 for r in rows if r['phase']=='Disarmed'
                                    for k,v in r.items() if k.startswith('command_')))


if __name__ == '__main__':
    unittest.main()
