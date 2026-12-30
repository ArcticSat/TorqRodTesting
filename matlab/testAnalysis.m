% Magnetorquer Test Table Data Analysis
clear
close all

%% Import and format CSV
% save file as Date_orientation_distance_UMS
% ex: Nov23_perp_20cm_01 or Nov23_para_30cm_02
perp_file = 'Dec30_perp_30cm_01';
para_file = 'Dec30_para_30cm_01';
r = str2double(perp_file(end-6:end-5));
ums = perp_file(end-1:end);
% polarity, duty cycle %, mag_X (mG), mag_Y (mG), mag_Z (mG), full field (mG), current (mA), bg_std_X (nT), bg_std_Y (nT), bg_std_Z (nT)

%% Calculations

offset = deg2rad(0.5);

[perp_duty,perp_m_pos,perp_m_neg] = dipoleCalcs(perp_file,offset);
[para_duty,para_m_pos,para_m_neg] = dipoleCalcs(para_file,offset);

%% Plots

figure();
plot(perp_duty,perp_m_pos,'-*',perp_duty,perp_m_neg,'-*',...
    para_duty,para_m_pos,'-*',para_duty,para_m_neg,'-*');
grid on;
xlabel('duty cycle (%)');
ylabel('measured dipole (Am^2)');
title("Measured Dipole @ "+ r + " cm - UMS-0054-"+ ums);
legend('perp +','perp -','para +','para -','Location','NorthWest');

% figure();
% plot(I_pos,m_pos_lin,'*',I_neg,m_neg_lin,'*');
% xlabel('current (mA)');
% ylabel('linearized dipole (Am^2/mA)');
% title("Linearized Dipole @ "+ r + " m");
% legend('positive','negative');