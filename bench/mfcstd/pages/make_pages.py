#!/usr/bin/env python3
"""Build performance.html (Targetcore) and performance-msgcore.html (Msgcore) in bench/mfcstd/.

Usage: python bench/mfcstd/pages/make_pages.py

Reads the comparison tables in ../results/round*/{windows,linux}.csv (written by compare.py)
and the hand-written parts in this folder: page.css, *-final.html (the final-figures section)
and *-body.html (the explanatory sections; {READ}, {CASES} and {METHOD} are filled in here).
A bar is new p50 / old p50 as a percentage; its colour is compare.py's verdict.
To add a round: add its CSVs, add a key to ROUNDS, and name the key in a series below.
Set MAKE_PAGES_OUT to a folder to write the two pages there instead, e.g. to diff them against the committed copies.
"""
import csv, html, os
E = html.escape
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.dirname(HERE) + os.sep
DEST = os.path.join(os.environ.get('MAKE_PAGES_OUT', OUT), '')  # where the two pages go; set to check output without overwriting
ROUNDS = {'w1': 'round1/windows', 'w2': 'round2/windows', 'w3': 'round3/windows', 'w4': 'round4/windows',
          'w5': 'round5/windows', 'w6': 'round6/windows', 'l1': 'round1/linux', 'l2': 'round2/linux',
          'l4': 'round4/linux', 'l5': 'round5/linux', 'l6': 'round6/linux'}

def load_rounds():
    data = {}
    for key, rel in ROUNDS.items():
        path = os.path.join(OUT, 'results', *rel.split('/')) + '.csv'
        with open(path, encoding='utf-8', newline='') as f:
            for r in csv.DictReader(f):
                try:
                    o, n = float(r['old_p50']), float(r['new_p50'])
                except ValueError:
                    continue
                v = 'f' if 'faster' in r['verdict'] else 's' if 'SLOWER' in r['verdict'] else 'n'
                data.setdefault(f"{r['bench']}|{r['case']}|{r['param']}", {})[key] = [round(n / o * 100, 1), v]
    return data

def part(name):
    with open(os.path.join(HERE, name), encoding='utf-8') as f:
        return f.read()

D = load_rounds()

def g(key, r): return D.get(key, {}).get(r)
def inv(v): return None if v is None else [round(10000 / v[0], 1), {'s': 'f', 'f': 's', 'n': 'n'}[v[1]]]
def _b(lbl, tip, inner, val):
    return f'<div class="b" tabindex="0"><span class="bl"><span class="lt" data-tip="{E(tip)}">{lbl}</span></span><div class="bt">{inner}</div>{val}</div>'
def base(tip, plat='Windows'):
    return _b(plat + ', MFC', tip, f'<i class="m" style="width:calc({100/150*100:.4f}% + 1px)"></i>', '<span class="bv m">100%</span>')
def bar(lbl, v, tip=''):
    if not v:
        return _b(lbl, tip, '', '<span class="bv">not measured</span>')
    w = min(v[0], 150) / 150 * 100
    return _b(lbl, tip, f'<i class="{v[1]}" style="width:calc({w:.4f}% + 1px)"></i>', f'<span class="bv {v[1]}">{v[0]:.0f}%</span>')

CSS = part('page.css')
STACKJS = """<script>new MutationObserver(()=>{for(const c of document.querySelectorAll('.stack td:not([data-l])')){let i=0,p=c;while(p=p.previousElementSibling)i+=p.colSpan;c.dataset.l=c.closest('table').rows[0].cells[i]?.textContent||''}}).observe(document,{childList:true,subtree:true})</script>"""
SCALE = '<div class="hrow ruler" aria-hidden="true"><span class="cn"></span><span class="bars"><div class="b"><span class="bl"></span><div class="rt"><i style="left:0.0000%"></i><span class="" style="left:calc(0.0000% + .5px)">0</span><i style="left:6.6667%"></i><span class="o q" style="left:calc(6.6667% + .5px)">10</span><i style="left:13.3333%"></i><span class="q" style="left:calc(13.3333% + .5px)">20</span><i style="left:20.0000%"></i><span class="o q" style="left:calc(20.0000% + .5px)">30</span><i style="left:26.6667%"></i><span class="q" style="left:calc(26.6667% + .5px)">40</span><i style="left:33.3333%"></i><span class="o" style="left:calc(33.3333% + .5px)">50</span><i style="left:40.0000%"></i><span class="q" style="left:calc(40.0000% + .5px)">60</span><i style="left:46.6667%"></i><span class="o q" style="left:calc(46.6667% + .5px)">70</span><i style="left:53.3333%"></i><span class="q" style="left:calc(53.3333% + .5px)">80</span><i style="left:60.0000%"></i><span class="o q" style="left:calc(60.0000% + .5px)">90</span><i style="left:66.6667%" class=h></i><span class="h" style="left:calc(66.6667% + .5px)">100</span><i style="left:73.3333%"></i><span class="o q" style="left:calc(73.3333% + .5px)">110</span><i style="left:80.0000%"></i><span class="q" style="left:calc(80.0000% + .5px)">120</span><i style="left:86.6667%"></i><span class="o q" style="left:calc(86.6667% + .5px)">130</span><i style="left:93.3333%"></i><span class="q" style="left:calc(93.3333% + .5px)">140</span><i style="left:100.0000%"></i><span class="o" style="left:calc(100.0000% + .5px)">150</span></div><span class="bv ru">%</span></div></span></div>'

def groups(G, series):
    out = []
    for grp in G:
        rows = []
        for c in grp['cases']:
            name, param, key, what = c[:4]
            opts = c[4] if len(c) > 4 else {}
            f = inv if opts.get('inv') else (lambda v: v)
            bars = base(grp.get('was', 'MFC build')) + ''.join(bar(lbl, f(g(key, r)), tip(grp)) for lbl, r, cond, tip in series if cond(grp))
            rows.append(f'<details class="case"><summary><span class="cn">{E(name)}<small>{E(param)}</small></span><span class="bars">{bars}</span></summary><p>{E(what)}</p></details>')
        chg = (f'<p class="chg">MFC <b><code>{E(grp["was"])}</code></b> → drop-in <b><code>{E(grp["drop"])}</code></b> → now <b><code>{E(grp["now"])}</code></b></p>'
               if grp.get('was') else '')
        out.append(f'<div class="grp"><div class="gh"><h3>{E(grp["t"])}</h3><span class="st {grp["sc"]}">{E(grp["st"])}</span></div>'
                   f'<p class="about">{E(grp["about"])}</p>{chg}{SCALE}{"".join(rows)}</div>')
    return ''.join(out)

def hb(name, param, key, series, was):
    return f'<div class="hrow"><span class="cn">{name}<small>{param}</small></span><span class="bars">{base(was)}{"".join(bar(l, g(key, r), t) for l, r, t in series)}</span></div>'

def page(title, search, h1, sub, lede, bake, hero, heroCap, nav, body, other):
    return f'''<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>{title}</title>
<meta name="claude:search" content="{E(search)}">
<link rel="preconnect" href="https://fonts.googleapis.com"><link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
<link href="https://fonts.googleapis.com/css2?family=Literata:opsz,wght@7..72,400;7..72,600;7..72,700&display=swap" rel="stylesheet">
<style>{CSS}</style>{STACKJS}</head><body>
<header class="band"><div class="wrap hero"><div>
<div class="status">Released in Targetcore 3.16.0 and Msgcore 4.1.0</div>
<h1>{h1}</h1><p class="sub">{sub}</p><p class="lede">{lede}</p><p class="lede">{bake}</p>
<p class="meta">MSCS performance notes · December 2026 · Ivyware · {other}</p></div>
<figure class="fig">{hero}<p class="cap">{heroCap}</p></figure></div></header>
<nav class="scroll" aria-label="Sections">{nav}</nav>
{body}
<footer class="band"><div class="wrap"><p>Benchmarks, scripts and the raw results of every round are in the Targetcore repository under <code>bench/mfcstd/</code>, on master from Targetcore 3.16.0. MSCS is Apache-2.0. <a href="https://github.com/IvywareAU">github.com/IvywareAU</a> · <a href="https://ivyware.com.au/">ivyware.com.au</a></p><p>Ivyware Pty Ltd · Melbourne, Victoria, Australia</p></div></footer>
</body></html>'''

READ_COMMON = '''<h2>How to read the bars</h2>
<p><b>MFC is the baseline, at 100%.</b> Every bar is the time the new code takes for the same operation, as a percentage of the time MFC's container takes. 116% means 16% slower; 64% means it takes 36% less time. Shorter is better. The first bar of every case is MFC itself, ending at 100%; the bars below it are measured against that one. The ruler above the bars is marked every 10%: 0 is where every bar starts, 100 is where the MFC bar ends. Point at a bar to see which container it measures.</p>
<div class="keyrow"><span><i style="background:var(--blue)"></i>Faster, and the runs did not overlap</span><span><i style="background:var(--red)"></i>Slower, and the runs did not overlap</span><span><i style="background:var(--grey)"></i>Within spread: the runs overlapped</span></div>
<p>Each side ran 10 times, in turns, on the same pinned cores; a bar is the median of the 10 runs. A difference counts only when the slowest run of one side is still faster than the fastest run of the other. Anything else is "within spread", however large the percentage looks.</p>
<p><b>Windows</b> compares against real MFC <code>CList</code> and <code>CMap</code>. <b>Linux</b> compares against the project's MFC compatibility shim, which is itself built on the standard library, so Linux shows the cost of the rewrite rather than of leaving MFC. Click any case to see what one operation is.</p>'''

METHOD = '''<section class="band" id="method"><div class="wrap"><h2>Both sides are built from source and run in turns on the same cores</h2>
<p>The old side is the released code: Targetcore 3.15.3 with Msgcore 4.0.1. The new side is the substitution branch, rebased onto the same release, so every bug fix is on both sides and only the containers differ. One benchmark binary is built per side, against that side's own headers and libraries.</p>
<div class="steps"><div><b>Interleave</b><p>10 runs per side. The sides take turns and which goes first alternates, so drift on the machine hits both.</p></div><div><b>Pin</b><p>Every run on cores 0–3; on Windows at High priority. Windows and Linux never run at the same time.</p></div><div><b>Summarise</b><p>Each run reports the median (p50) time per operation; the bar is the median of the 10 runs' p50s.</p></div><div><b>Check races</b><p>The new side is also run under ThreadSanitizer on Linux: 0 reports in every round.</p></div></div>
<div class="scroll" style="margin-top:22px"><table><thead><tr><th>Platform</th><th>Machine</th><th>Compiler</th></tr></thead><tbody><tr><td>Windows 11</td><td>12-core desktop</td><td>MSVC 19.52 (Visual Studio 2026), x64 Release</td></tr><tr><td>Ubuntu</td><td>4-core VM on the same host</td><td>GCC 15.2, Release; a TSan build for the race check</td></tr></tbody></table></div></div></section>'''

# ---------------- Targetcore ----------------
TG = [
 dict(t='Pump timer queue', was='CList', drop='std::list', now='std::vector, sorted last deadline first', st='Drop-in slower; replaced in round 2', sc='f', changed=1,
  about='Each pump keeps its pending timers in deadline order. Setting a timer finds its place in the order, killing one finds and removes it, and the pump fires the earliest.',
  cases=[('Timer set', '16 timers queued', 'mfcstd|timer_set|D=16', "A fresh pump on a worker thread; 16 timers are set with random deadlines. One operation is one SetP2PmsgTimer, averaged while the queue fills from empty to 16. Each set finds the new timer's place in the deadline order."),
   ('Timer set', '250 timers queued', 'mfcstd|timer_set|D=250', 'The same with 250 timers, so each set searches a longer queue.'),
   ('Timer kill', '16 timers queued', 'mfcstd|timer_kill|D=16', 'The 16 timers are killed in random order. One operation is one KillP2PmsgTimer: find the timer in the queue and remove it.'),
   ('Timer kill', '250 timers queued', 'mfcstd|timer_kill|D=250', 'The same with 250 timers.')]),
 dict(t='Event sink list', was='CList', drop='std::list', now='std::vector', st='Drop-in slower; replaced in round 2', sc='f', changed=1,
  about='Every event sink a process opens, for logging or UI notification. Opening adds one, closing finds and removes it, and enumeration walks them all.',
  cases=[('Sink enumerate', '64 sinks open', 'mfcstd|sink_enum|N=64', "With 64 sinks open, one full walk over them with EnumP2PeventSink. Each step passes the previous sink's ID, so the list is searched again at every step: one walk visits about N²/2 entries."),
   ('Sink enumerate', '1,024 sinks open', 'mfcstd|sink_enum|N=1024', 'The same with 1,024 sinks: a stress case, far beyond the few sinks a real process opens, where memory layout matters most.'),
   ('Sink open and close', '64 sinks open', 'mfcstd|sink_churn|N=64', 'With 64 sinks already open, open one more with CreateP2PeventSink and close it with CloseP2PeventSink. Closing searches the list for it.'),
   ('Sink open and close', '1,024 sinks open', 'mfcstd|sink_churn|N=1024', 'The same with 1,024 sinks already open.')]),
 dict(t='Hub connection lists', was='CList', drop='std::list', now='std::pmr::list on a per-hub pool', st='Faster with pooled nodes; adopted in round 6', sc='f', changed=1,
  about='Each hub lists its connections in the order they arrived. Routing a message and enumerating connections walk this list; connecting and disconnecting add and remove entries.',
  cases=[('Connection walk', '16 connections', 'mfcstd|con_enum|K=16', 'A server hub with 16 accepted loopback TCP connections. One operation is one full EnumP2PmsgCon walk over them.'),
   ('Connection walk', '64 connections', 'mfcstd|con_enum|K=64', 'The same with 64 connections.'),
   ('Connect, log in, close', '20 clients in turn', 'mfcstd|con_churn|cycles=20', 'A client hub connects to the server, logs in and closes, 20 times one after another; one operation is the batch of 20. It adds to and removes from the connection lists and registries, but thread, socket and login work dominate the time.')]),
 dict(t='Connection snapshot', was='CList', drop='std::vector', now='std::vector', st='Equal', sc='n',
  about="A pinned copy of a hub's connections that a caller can walk without holding the hub's lock.",
  cases=[('Snapshot and release', '64 connections', 'mfcstd|con_retain|K=64', 'RetainP2PmsgCons copies the 64 connections into a pinned snapshot, which is then released. One operation is one snapshot and release.')]),
 dict(t='Hub registry', was='CMap', drop='std::unordered_map', now='std::unordered_map', st='Equal or faster on Windows', sc='f',
  about='Maps each hub ID to its hub, under a process-wide lock. Asked whenever a call names a hub.',
  cases=[('Hub lookup', '1 thread asking', 'mfcstd|hub_exists|H=32,T=1', '32 hubs run, each on its own thread. One thread calls P2PmsgHubExists for random hub IDs; one operation is one call.'),
   ('Hub lookup', '4 threads asking at once', 'mfcstd|hub_exists|H=32,T=4', "The same with four threads calling at once, so they contend for the registry's lock. On the 4-core Linux VM the four threads also share cores with the hubs' own threads.")]),
 dict(t='Pump registry', was='CMap', drop='std::unordered_map', now='std::unordered_map', st='Within spread in round 6; slower with 4 threads in rounds 1–3', sc='n',
  about='Maps each thread ID to its message pump, under a shared lock. Asked whenever a call names a pump.',
  cases=[('Pump lookup', '1 thread asking', 'mfcstd|pump_exists|H=32,T=1', '32 hubs, each with its pump. One thread calls P2PmsgPumpExists for random pumps; one operation is one call.'),
   ('Pump lookup', '4 threads asking at once', 'mfcstd|pump_exists|H=32,T=4', 'The same with four threads calling at once, so they contend for the lock. Rounds 1–3 had it 17–21% slower on Windows; in round 6 it is within spread. The locked section has not been profiled yet.')]),
 dict(t='Pump message queue', was='CList', drop='std::deque', now='std::deque', st='Windows posting 17% above MFC, within spread', sc='n',
  about='The queue of messages waiting for a pump to process them. Every message a hub handles passes through one. Measured from round 2 on; the code did not change between rounds.',
  cases=[('Post to a pump', '64 messages queued', 'mfcstd|pump_post|N=64', "A hub whose pump never runs, so nothing drains its queue. 64 messages are posted with PostP2Pmsg; one operation is one post. On Windows most of the time is the message handshake, not the queue. MSVC's std::deque holds only two pointers per block, so it allocates on every second push."),
   ('Post to a pump', '1,024 messages queued', 'mfcstd|pump_post|N=1024', 'The same with 1,024 messages.'),
   ('Cycle the queue', '64 messages queued', 'mfcstd|pump_cycle|N=64', 'FlushP2Pmsg takes every message off the head of the queue and puts it back on the tail, because none has a connection to go to. One operation is one message moved.')]),
 dict(t='Connection send queue', was='CList', drop='std::deque', now='std::deque', st='Equal or faster', sc='f',
  about="Each connection's outgoing messages, kept in priority order. Measured from round 2 on; the code did not change between rounds.",
  cases=[('Queue to send', '1,024 messages, one priority', 'mfcstd|con_sendq_post|mix=normal,N=1024', 'One connection that is never opened. 1,024 messages are queued with PostP2PeerMsg, all at normal priority, so each one is appended. One operation is one message.'),
   ('Queue to send', '1,024 messages, mixed priorities', 'mfcstd|con_sendq_post|mix=mixed,N=1024', 'The same with random priorities, so each message is inserted in priority order: a walk of the queue on both sides.'),
   ('Take the next to send', '1,024 messages queued', 'mfcstd|con_sendq_get|mix=mixed,N=1024', 'GetP2PeerMsg takes the next message off the front of the queue. One operation is one message.')]),
 dict(t='Whole stack', st='Within spread in every round', sc='n',
  about='Messages sent between hubs over loopback TCP, through routing, queues, pumps and handlers: every container above takes part. Throughput is shown as time per message, so shorter is better here too.',
  cases=[('Message to the last connection', 'hub with 64 connections', 'perf_fanout|lat_last|C=64/A/wsa', 'One sending hub and 64 receiving hubs, all connected to a relay hub over one loopback TCP listener. One message at a time goes to the receiver that connected last, so routing walks the whole connection list. One operation is one delivered message.'),
   ('Stream to the last connection', 'hub with 64 connections', 'perf_fanout|thr_last|C=64/A/wsa', 'The same route with many messages in flight. Measured in messages per second, shown here as time per message.', {'inv': 1}),
   ('Message along a chain', '4 relay hops', 'perf_fanout|lat|H=4/A/wsa', 'A message relayed through a chain of hubs to its destination, one at a time. One operation is one delivered message.')]),
]
NOW = lambda gr: gr.get('now', 'std build').replace(' (drop-in kept)', '')
TS = [('Windows, drop-in', 'w1', lambda gr: gr.get('changed'), lambda gr: gr['drop']), ('Windows, final', 'w6', lambda gr: True, NOW), ('Linux, final', 'l6', lambda gr: True, lambda gr: NOW(gr) + ' (Linux: against the MFC shim)')]
tser = [('Windows, drop-in', 'w1', 'std::list'), ('Windows, final', 'w6', 'std::vector')]
thero = ('<h4>The two Targetcore containers the drop-in made slower on Windows, and after the fix</h4>' + SCALE +
         hb('Timer set', '250 timers queued', 'mfcstd|timer_set|D=250', tser, 'CList') + hb('Timer kill', '250 timers queued', 'mfcstd|timer_kill|D=250', tser, 'CList') +
         hb('Sink enumerate', '1,024 sinks open', 'mfcstd|sink_enum|N=1024', tser, 'CList') + hb('Sink open and close', '1,024 sinks open', 'mfcstd|sink_churn|N=1024', tser, 'CList'))
tbody = part('targetcore-final.html') + part('targetcore-body.html').replace('{READ}', READ_COMMON).replace('{CASES}', groups(TG, TS)).replace('{METHOD}', METHOD)
tnav = '<a href="#bakeoff">Bake-off</a><a href="#final">Round 6 figures</a><a href="#read">How to read</a><a href="#why">Why the drop-in failed</a><a href="#tried">What we tried</a><a href="#cases">Every case</a><a href="#lessons">Lessons</a><a href="#method">Method</a><a href="performance-msgcore.html">Msgcore page</a>'
T = page('Targetcore container performance',
 'A technical report on replacing MFC CList and CMap with standard C++ containers in Targetcore, a peer-to-peer message routing library, measured against the MFC originals on Windows and Linux. It explains why a direct drop-in was slower on Windows, what replaced the two slow containers, and every benchmark case with a click-to-open explanation. Bar charts against an MFC baseline of 100%, styled like a scientific paper. Includes a December 14 bake-off of eight container designs on Windows and Ubuntu.',
 'A direct drop-in of standard containers for MFC was slower on Windows', 'MFC recycles list nodes; <code>std::list</code> asks the heap every time',
 'Targetcore is moving its internal <code>CList</code> and <code>CMap</code> collections to standard C++. Swapping each one for its closest standard container made two of them slower on Windows. Both were rebuilt on <code>std::vector</code> and are now faster than MFC. Round 6 then measured the best container for each place together: no case is slower than MFC on either platform. One item is still watched: posting to a pump on Windows has a median 17% above MFC, within spread.',
 '<b>December 14 bake-off:</b> eight container designs re-measured on one clean base, three code placements on Windows and once on Ubuntu. The set from these rounds, with ring-buffer queues added, won on both platforms and was released as Targetcore 3.16.0 with Msgcore 4.1.0. <a href="#bakeoff">Bake-off results</a>',
 thero, "Time per operation as a percentage of MFC's time on Windows. Drop-in: round 1, <code>std::list</code>. Final: round 6, the whole best set measured together. Every case is explained further down.",
 tnav, tbody, '<a href="performance-msgcore.html">Msgcore results</a>')
with open(DEST + 'performance.html', 'w', encoding='utf-8') as f: f.write(T)

# ---------------- Msgcore ----------------
MG = [
 dict(t='Heap allocation registry', was='CMap', drop='std::unordered_set', now='open-addressing set in one std::vector (proposed)', st='Drop-in slower on Windows; fixed by open addressing', sc='f', reg=1,
  about='A standalone Msgcore object or list keeps each piece of its data in its own heap block. The heap records every block it hands out so that closing the heap can free them all. The record is updated on every allocation and every free. The first three blocks sit in fixed slots; the registry holds the rest.',
  cases=[('List append', '64 elements', 'msgcore_bench|list_append|64', 'Build a standalone Msgcore list of 64 integers with AddListTail. One operation is one element: a heap block plus an entry in the registry.'),
   ('List append', '512 elements', 'msgcore_bench|list_append|512', 'The same with 512 elements.'),
   ('Fill and drain a list', '64 elements', 'msgcore_bench|list_fill_drophead|64', 'Append 64 elements, then DropHead until the list is empty. One operation is the whole list: 64 registry inserts and 64 removals.'),
   ('Fill and drain a list', '512 elements', 'msgcore_bench|list_fill_drophead|512', 'The same with 512 elements.')]),
 dict(t='Trigger registry', was='CMap of CList', drop='std::unordered_map of std::list', now='std::unordered_map of std::list', st='Equal', sc='n',
  about='The change notifications armed on a store, filed by field address. Every reported write looks here.',
  cases=[('Write, triggers elsewhere', '1 MB store, 64 triggers', 'msgstore_bench|write_trig|1MB/64else', 'In a 1 MB store, write one integer and report the change with TriggerUPDATE, with 64 triggers armed on other fields. One operation is one write and report.'),
   ('Write, trigger on it', '1 MB store', 'msgstore_bench|write_trig|1MB/1on', 'The same with a trigger armed on the written field, so it fires.')]),
 dict(t='Path splitter', was='CList', drop='std::vector', now='std::vector', st='Equal on Windows, faster on Linux', sc='f',
  about='Splits a dotted path such as .Store.g0.r1.f0 into its parts before walking the store to it.',
  cases=[('Resolve a path', '1 MB store, 4 levels', 'msgstore_bench|rootpath|1MB/depth4', 'RootPath2Object finds an object four levels down in a 1 MB store. One operation is one path, split and walked.'),
   ('Resolve a path', '1 MB store, 16 levels', 'msgstore_bench|rootpath|1MB/depth16', 'The same, 16 levels down.')]),
 dict(t='Reading a received message', st='Never uses the registry; watched for side effects', sc='n', reg=1,
  about='These cases read a message as received, from its contiguous heap, and never touch the allocation registry. They are here because the pooled fix moved them on Windows; the open-addressing fix did not.',
  cases=[('Find a field by name', '8 fields, first and last in turn', 'msgcore_bench|lookup_alt|8', 'On a received message of 8 fields, SelectItem alternately finds the first and the last field, so every lookup walks the sibling list. One operation is one lookup.'),
   ('Read through a field reference', '64 fields', 'msgcore_bench|fieldref_read|64', 'A field reference to the last of 64 fields resolves its path and reads the integer, every time. One operation is one read.'),
   ('Read attributes', '8 attributes', 'msgcore_bench|attr_read|8', 'Read back 8 attributes declared on one field. One operation is reading all 8.')]),
]
POOL = 'std::pmr::unordered_set over std::pmr::unsynchronized_pool_resource'
OPEN = 'open-addressing set in one std::vector'
DROP = lambda gr: gr.get('drop', 'std build')
LX = ' (Linux: against the MFC shim)'
MS = [('Windows, drop-in', 'w3', lambda gr: True, DROP), ('Windows, pooled', 'w4', lambda gr: gr.get('reg'), lambda gr: POOL), ('Windows, open addr.', 'w5', lambda gr: gr.get('reg'), lambda gr: OPEN),
      ('Linux, drop-in', 'l2', lambda gr: True, lambda gr: DROP(gr) + LX), ('Linux, pooled', 'l4', lambda gr: gr.get('reg'), lambda gr: POOL + LX), ('Linux, open addr.', 'l5', lambda gr: gr.get('reg'), lambda gr: OPEN + LX)]
mser = [('Windows, drop-in', 'w3', 'std::unordered_set'), ('Windows, pooled', 'w4', POOL), ('Windows, open addr.', 'w5', OPEN)]
mhero = ('<h4>The Msgcore registry the drop-in made slower on Windows, and the two fixes</h4>' + SCALE +
         hb('List append', '64 elements', 'msgcore_bench|list_append|64', mser, 'CMap') + hb('Fill and drain a list', '64 elements', 'msgcore_bench|list_fill_drophead|64', mser, 'CMap') +
         hb('Find a field by name', 'never touches the registry', 'msgcore_bench|lookup_alt|8', mser, 'MFC build') + hb('Read through a field reference', 'never touches the registry', 'msgcore_bench|fieldref_read|64', mser, 'MFC build'))
mbody = part('msgcore-final.html') + part('msgcore-body.html').replace('{READ}', READ_COMMON).replace('{CASES}', groups(MG, MS)).replace('{METHOD}', METHOD)
mnav = '<a href="#bakeoff">Bake-off</a><a href="#final">Round 6 figures</a><a href="#read">How to read</a><a href="#why">Why the drop-in was slower</a><a href="#tried">What we tried</a><a href="#cases">Every case</a><a href="#method">Method</a><a href="performance.html">Targetcore page</a>'
M = page('Msgcore container performance',
 'A technical report on replacing MFC CList and CMap with standard C++ containers in Msgcore, a structured message store library, measured against the MFC originals on Windows and Linux. It explains why one registry got slower on Windows after a direct drop-in, the two fixes compared, and every benchmark case with a click-to-open explanation. Bar charts against an MFC baseline of 100%. Includes a December 14 bake-off re-measurement on Windows and Ubuntu.',
 'A direct drop-in was slower in one Msgcore registry on Windows', "MFC's <code>CMap</code> recycles its entries; <code>std::unordered_set</code> allocates one per entry",
 "Msgcore is moving its internal <code>CList</code> and <code>CMap</code> collections to standard C++. Swapping each for its closest standard container left Msgcore as fast as before everywhere except one place: building lists on Windows, where the heap's allocation registry now calls the heap for every entry. Of two fixes tried, an open-addressing set in a single vector brings it back to MFC's speed without side effects.",
 '<b>December 14 bake-off:</b> re-measured on one clean base, in three code placements on Windows and once on Ubuntu. The open-addressing registry and the standard containers held up on both, and they were released as Msgcore 4.1.0 with Targetcore 3.16.0. <a href="#bakeoff">Bake-off results</a>',
 mhero, "Time per operation as a percentage of MFC's time on Windows. Drop-in: round 3. Pooled: round 4. Open addressing: round 5. The two lower cases never touch the registry: the pooled fix moved them anyway, the open-addressing fix did not.",
 mnav, mbody, '<a href="performance.html">Targetcore results</a>')
with open(DEST + 'performance-msgcore.html', 'w', encoding='utf-8') as f: f.write(M)
print('wrote', DEST + 'performance.html', len(T), 'and performance-msgcore.html', len(M))
