% Magnetorquer Test Table Data Analysis
clear
close all

%% Import and format CSV
% save file as Date_orientation_distance_UMS
% ex: Nov23_perp_20cm_01 or Nov23_para_30cm_02
filename = 'Dec11_perp_30cm_05_2';
results = readtable(filename, TextType='string');

posTable = results(results.polarity == 1,:);
negTable = results(results.polarity == -1,:);

% polarity, duty cycle %, mag_X (mG), mag_Y (mG), mag_Z (mG), full field (mG), current (mA), bg_std_X (nT), bg_std_Y (nT), bg_std_Z (nT)

%% Calculations

mu_0 = pi*4e-3; % G*m/A

if(contains(filename,'20cm'))
    r = 0.2; % [m]
elseif(contains(filename,'30cm'))
    r = 0.3; % [m]
else
    r = 0.0;
    fprintf('error. could not determine distance.\n');
end

if(contains(filename,'perp'))
    m = @(B)(2*pi*B*r^3)/mu_0;

elseif(contains(filename,'para'))
    m = @(B)(4*pi*B*r^3)/mu_0;
else
    m = 0;
    fprintf('error. could not determine orientation.\n');
end
duty = posTable.duty_cycle;
B_pos = posTable.full_field.*1e-3;
I_pos = posTable.current;
B_neg = negTable.full_field.*1e-3;
I_neg = negTable.current;

m_pos_meas = m(B_pos);
m_neg_meas = m(B_neg);

m_pos_lin = m_pos_meas./I_pos;
m_neg_lin = m_neg_meas./I_neg;

%% Plots

figure();
plot(duty,m_pos_meas,'*',duty,m_neg_meas,'*');
xlabel('duty cycle (%)');
ylabel('measured dipole (Am^2)');
title("Measured Dipole @"+ r + " m");
legend('positive','negative');

figure();
plot(I_pos,m_pos_lin,'*',I_neg,m_neg_lin,'*');
xlabel('current (mA)');
ylabel('linearized dipole (Am^2/mA)');
title("Linearized Dipole @ "+ r + " m");
legend('positive','negative');