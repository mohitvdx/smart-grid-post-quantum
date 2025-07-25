# Smart Grid Simulation Output Tables

## Table 1: Detailed Timings for 5 Smart Meters per Fog Node (ms)

| Fog Node | Encryption (ms)<br/><sub><code>enc = total_enc / (cycles × meters)</code></sub> | Auth Tag (ms)<br/><sub><code>tag = total_tag / (cycles × meters)</code></sub> | Auth Verification (ms)<br/><sub><code>authv = total_authv / (cycles × pkts)</code></sub> | Aggregation (ms)<br/><sub><code>agg = total_agg / cycles</code></sub> |
|:--------:|:----------------:|:--------------:|:---------------------:|:----------------:|
| 1 | <b>83.169</b> | <b>0.001</b> | <b>20.699</b> | <b>2.806</b> |
| 2 | <b>71.189</b> | <b>0.002</b> | <b>21.621</b> | <b>2.908</b> |
| 3 | <b>69.567</b> | <b>0.002</b> | <b>21.069</b> | <b>2.942</b> |
| 4 | <b>67.393</b> | <b>0.001</b> | <b>20.966</b> | <b>2.875</b> |
| 5 | <b>69.176</b> | <b>0.001</b> | <b>20.467</b> | <b>2.843</b> |
| 6 | <b>69.312</b> | <b>0.002</b> | <b>20.716</b> | <b>2.736</b> |

| Control Center | Auth (all fogs, ms)<br/><sub><code>cc_auth = total_cc_auth / cycles</code></sub> | Aggregation (ms)<br/><sub><code>cc_agg = total_cc_agg / cycles</code></sub> | Decryption (ms)<br/><sub><code>cc_dec = total_cc_dec / cycles</code></sub> |
|:-------------:|:-------------------:|:----------------:|:---------------:|
| CC | <b>11.182</b> | <b>0.010</b> | <b>0.016</b> |

---

## Table 2: Timings for 10, 20, 30, 40, 50 Smart Meters (ms)

| Smart Meters | Encryption Time (ms)<br/><sub><code>enc = N × avg_enc</code></sub> | Auth Tag Time (ms)<br/><sub><code>tag = N × avg_tag</code></sub> | Fog Auth Verif (ms)<br/><sub><code>authv = N × avg_authv</code></sub> |
| Smart Meters | Encryption Time (ms)<br/><sub><code>enc = N × avg_enc</code></sub> | Auth Tag Time (ms)<br/><sub><code>tag = N × avg_tag</code></sub> | Fog Auth Verif (ms)<br/><sub><code>authv = N × avg_authv</code></sub> |
|:------------:|:----------------------------------:|:--------------------------------:|:--------------------------------------:|
| 10 | <b>81.083</b> | <b>0.001</b> | <b>200.307</b> |
| 20 | <b>151.377</b> | <b>0.002</b> | <b>438.063</b> |
| 30 | <b>228.384</b> | <b>0.003</b> | <b>611.153</b> |
| 40 | <b>295.596</b> | <b>0.004</b> | <b>809.665</b> |
| 50 | <b>397.400</b> | <b>0.005</b> | <b>999.822</b> |

---

## Table 3: Computation and Cryptography Time for 100, 200, 300, 400, 500 Operations (ms)

| Operations | Encryption (ms)<br/><sub><code>enc = N × avg_enc</code></sub> | Auth Tag (ms)<br/><sub><code>tag = N × avg_tag</code></sub> | Fog Auth Verif (ms)<br/><sub><code>authv = N × avg_authv</code></sub> | Aggregation (ms)<br/><sub><code>agg = N × avg_agg</code></sub> | Decryption (ms)<br/><sub><code>dec = N × avg_dec</code></sub> |
|:----------:|:----------------------------------:|:-------------------------------:|:--------------------------------------:|:-----------------------------------:|:-----------------------------------:|
| 100 | <b>760.911</b> | <b>0.009</b> | <b>2116.652</b> | <b>276.986</b> | <b>0.018</b> |
| 200 | <b>1627.722</b> | <b>0.019</b> | <b>3992.404</b> | <b>584.294</b> | <b>0.036</b> |
| 300 | <b>2371.515</b> | <b>0.030</b> | <b>6312.538</b> | <b>838.400</b> | <b>0.053</b> |
| 400 | <b>2977.191</b> | <b>0.037</b> | <b>8744.620</b> | <b>1107.940</b> | <b>0.067</b> |
| 500 | <b>4038.771</b> | <b>0.047</b> | <b>10232.792</b> | <b>1460.747</b> | <b>0.085</b> |

---

## Table 4: End-to-End and Transmission Breakdown for 10, 20, 30, 40, 50 Smart Meters (ms)

| Smart Meters | Meter→Fog Comm (ms)<br/><sub><code>comm1 = (tot_m2f × N) / tot_meters</code></sub> | Fog→CC Comm (ms)<br/><sub><code>comm2 = (tot_f2cc × N) / tot_meters</code></sub> | Total Time (ms)<br/><sub><code>total = comm1 + comm2 + enc + tag + agg + dec + cc_auth + cc_agg</code></sub> |
|:------------:|:-----------------------------------------------------:|:-----------------------------------------------:|:---------------------------------------------------------------:|
| 10 | <b>0.100</b> | <b>0.005</b> | <b>2184.503</b> |
| 20 | <b>0.200</b> | <b>0.009</b> | <b>2184.608</b> |
| 30 | <b>0.299</b> | <b>0.014</b> | <b>2184.712</b> |
| 40 | <b>0.399</b> | <b>0.019</b> | <b>2184.817</b> |
| 50 | <b>0.499</b> | <b>0.023</b> | <b>2184.921</b> |

---
