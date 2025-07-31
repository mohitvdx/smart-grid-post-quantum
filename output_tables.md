# Smart Grid Simulation Output Tables

## Table 1: Detailed Timings for 5 Smart Meters per Fog Node (ms)

| Fog Node | Encryption (ms)<br/><sub><code>enc = total_enc / (cycles × meters)</code></sub> | Auth Tag (ms)<br/><sub><code>tag = total_tag / (cycles × meters)</code></sub> | Auth Verification (ms)<br/><sub><code>authv = total_authv / (cycles × pkts)</code></sub> | Aggregation (ms)<br/><sub><code>agg = total_agg / cycles</code></sub> |
|:--------:|:----------------:|:--------------:|:---------------------:|:----------------:|
| 1 | <b>99.566</b> | <b>0.002</b> | <b>30.285</b> | <b>4.233</b> |
| 2 | <b>96.973</b> | <b>0.001</b> | <b>30.249</b> | <b>4.314</b> |
| 3 | <b>95.491</b> | <b>0.002</b> | <b>30.668</b> | <b>3.981</b> |
| 4 | <b>92.290</b> | <b>0.004</b> | <b>29.987</b> | <b>4.144</b> |
| 5 | <b>97.729</b> | <b>0.003</b> | <b>30.452</b> | <b>4.157</b> |
| 6 | <b>95.951</b> | <b>0.002</b> | <b>30.964</b> | <b>4.302</b> |

| Control Center | Auth (all fogs, ms)<br/><sub><code>cc_auth = total_cc_auth / cycles</code></sub> | Aggregation (ms)<br/><sub><code>cc_agg = total_cc_agg / cycles</code></sub> | Decryption (ms)<br/><sub><code>cc_dec = total_cc_dec / cycles</code></sub> |
|:-------------:|:-------------------:|:----------------:|:---------------:|
| CC | <b>10.842</b> | <b>0.005</b> | <b>0.009</b> |

---

## Table 2: Timings for 10, 20, 30, 40, 50 Smart Meters (ms)

| Smart Meters | Encryption Time (ms)<br/><sub><code>enc = N × avg_enc</code></sub> | Auth Tag Time (ms)<br/><sub><code>tag = N × avg_tag</code></sub> | Fog Auth Verif (ms)<br/><sub><code>authv = N × avg_authv</code></sub> |
|:------------:|:----------------------------------:|:--------------------------------:|:--------------------------------------:|
| 10 | <b>95.949</b> | <b>0.002</b> | <b>302.623</b> |
| 20 | <b>194.727</b> | <b>0.003</b> | <b>600.485</b> |
| 30 | <b>276.524</b> | <b>0.004</b> | <b>939.549</b> |
| 40 | <b>370.962</b> | <b>0.006</b> | <b>1173.632</b> |
| 50 | <b>487.179</b> | <b>0.008</b> | <b>1453.066</b> |

---

## Table 3: Computation and Cryptography Time for 100, 200, 300, 400, 500 Operations (ms)

| Operations | Encryption (ms)<br/><sub><code>enc = N × avg_enc</code></sub> | Auth Tag (ms)<br/><sub><code>tag = N × avg_tag</code></sub> | Fog Auth Verif (ms)<br/><sub><code>authv = N × avg_authv</code></sub> | Aggregation (ms)<br/><sub><code>agg = N × avg_agg</code></sub> | Decryption (ms)<br/><sub><code>dec = N × avg_dec</code></sub> |
|:----------:|:----------------------------------:|:-------------------------------:|:--------------------------------------:|:-----------------------------------:|:-----------------------------------:|
| 100 | <b>943.396</b> | <b>0.014</b> | <b>3047.014</b> | <b>419.637</b> | <b>0.010</b> |
| 200 | <b>1954.178</b> | <b>0.028</b> | <b>5861.983</b> | <b>823.865</b> | <b>0.021</b> |
| 300 | <b>2919.068</b> | <b>0.045</b> | <b>8726.431</b> | <b>1244.404</b> | <b>0.032</b> |
| 400 | <b>3636.432</b> | <b>0.061</b> | <b>12105.867</b> | <b>1734.059</b> | <b>0.043</b> |
| 500 | <b>4508.479</b> | <b>0.075</b> | <b>14614.373</b> | <b>2006.638</b> | <b>0.051</b> |

---

## Table 4: End-to-End and Transmission Breakdown for 10, 20, 30, 40, 50 Smart Meters (ms)

| Smart Meters | Meter→Fog Comm (ms)<br/><sub><code>comm1 = (tot_m2f × N) / tot_meters</code></sub> | Fog→CC Comm (ms)<br/><sub><code>comm2 = (tot_f2cc × N) / tot_meters</code></sub> | Total Time (ms)<br/><sub><code>total = comm1 + comm2 + enc + tag + agg + dec + cc_auth + cc_agg</code></sub> |
|:------------:|:-----------------------------------------------------:|:-----------------------------------------------:|:---------------------------------------------------------------:|
| 10 | <b>0.077</b> | <b>0.005</b> | <b>2652.081</b> |
| 20 | <b>0.155</b> | <b>0.009</b> | <b>2652.163</b> |
| 30 | <b>0.232</b> | <b>0.014</b> | <b>2652.245</b> |
| 40 | <b>0.310</b> | <b>0.019</b> | <b>2652.327</b> |
| 50 | <b>0.387</b> | <b>0.023</b> | <b>2652.410</b> |

---
