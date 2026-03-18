// booth.h, line for line. A and M carry one guard bit.
export function multiply(multiplicand, multiplier, bits) {
  const wide = bits + 1, maskA = 2 ** wide - 1, maskQ = 2 ** bits - 1, signA = 2 ** (wide - 1);
  const m = multiplicand & maskA, steps = [];
  let a = 0, q = multiplier & maskQ, q1 = 0;
  for (let number = 1; number <= bits; number++) {
    const q0 = q & 1;
    let action = '';
    if (q0 === 1 && q1 === 0) { a = (a - m) & maskA; action = 'S'; } else if (q0 === 0 && q1 === 1) { a = (a + m) & maskA; action = 'A'; }
    q1 = q0;
    q = (q >> 1) | ((a & 1) << (bits - 1));
    a = (a >> 1) | (a & signA);
    steps.push({ number, action, a, q, q1 });
  }
  return { steps, result: ((a ^ signA) - signA) * 2 ** bits + q };
}

const binary = (value, bits) => (value & (2 ** bits - 1)).toString(2).padStart(bits, '0');

/** Reads "7 -3" or "7 -3 5". Returns an object with either steps or an error, as the sketch prints it. */
export function solve(text) {
  const [m, q, bits = 8] = text.trim().split(/\s+/).map(Number);
  if (![m, q, bits].every(Number.isInteger)) return { error: 'Type two whole numbers, for example: 7 -3' };
  if (bits < 2 || bits > 16) return { error: 'Choose a width from 2 to 16 bits.' };
  const half = 2 ** (bits - 1);
  if (m < -half || m >= half || q < -half || q >= half) return { error: `With ${bits} bits both numbers must be from ${-half} to ${half - 1}.` };
  return { m, q, bits, ...multiply(m, q, bits) };
}

export default {
  note: 'The last number is the width in bits, 2 to 16. Leave it out for 8.',
  controls: [{ type: 'text', id: 'line', label: 'Two numbers, and a width if you like', value: '7 -3 5', button: 'Multiply', examples: ['7 -3 5', '-8 -8 4', '100 -50', '-128 -128'] }],
  create: () => ({ answer: solve('7 -3 5'), changed: true }),
  act: { line(s, c, text) { s.answer = solve(text); s.changed = true; } },
  mount(stage, { el }, s) {
    const box = el('div', { className: 'registers', ariaLive: 'polite' });
    stage.append(box);
    return () => {
      if (!s.changed) return;
      s.changed = false;
      const { error, m, q, bits, steps, result } = s.answer;
      if (error) { box.replaceChildren(el('p', { className: 'registers-error' }, error)); return; }
      const code = (value, width) => el('td', {}, el('code', {}, binary(value, width)));
      const does = { S: 'subtract M, shift', A: 'add M, shift', '': 'shift' };
      const rows = steps.map((step) => el('tr', { className: step.action ? 'acts' : '' }, el('td', {}, step.number), code(step.a, bits + 1), code(step.q, bits), code(step.q1, 1), el('td', {}, does[step.action])));
      const heads = ['Step', 'A', 'Q', 'Q₋₁', 'What happened'].map((name) => el('th', { scope: 'col' }, name));
      box.replaceChildren(
        el('p', { className: 'registers-sum' }, `${m} × ${q} = `, el('b', {}, String(result))),
        el('div', { className: 'scroll' }, el('table', {}, el('thead', {}, el('tr', {}, ...heads)), el('tbody', {},
          el('tr', {}, el('td', {}, 'Start'), code(0, bits + 1), code(q, bits), code(0, 1), el('td', {}, 'M is ', el('code', {}, binary(m, bits + 1)))), ...rows))));
    };
  },
};
